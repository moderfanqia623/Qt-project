#include "IndexBar.h"
#include <QDateTime>
#include <QAction>
#include <QContextMenuEvent>
#include <QCursor>
#include <QIcon>
#include <QMenu>
#include <QPixmap>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidgetAction>
#include "QLMainInterfaceDef.h"
#include "ColorFontId.h"
#include "cmdmsgid.h"
#include "configtool.h"
#include "MarketGlobal.h"
#include "QlMsg.h"
#include "PublicView/PopupTrendView.h"

#if defined(Q_CC_MSVC)
#pragma execution_character_set("utf-8")
#endif

IMPLEMENT_CREATENEW(CQLIndexBar)

namespace {

QString knownIndexName(unsigned char exchange, const QString& code)
{
	if (exchange == QSE_SHANGHAI)
	{
		if (code == "000001") return "上证指数";
		if (code == "000002") return "A股指数";
		if (code == "000003") return "B股指数";
		if (code == "000004") return "工业指数";
		if (code == "000005") return "商业指数";
		if (code == "000006") return "地产指数";
		if (code == "000007") return "公用指数";
		if (code == "000008") return "综合指数";
		if (code == "000009") return "上证380";
		if (code == "000010") return "上证180";
		if (code == "000011") return "基金指数";
		if (code == "000015") return "红利指数";
		if (code == "000016") return "上证50";
		if (code == "000017") return "新综指";
		if (code == "000018") return "180金融";
		if (code == "000046") return "上证中小";
		if (code == "000300") return "沪深300";
		if (code == "000688") return "科创50";
	}
	else if (exchange == QSE_SHENZHEN)
	{
		if (code == "399001") return "深证成指";
		if (code == "399004") return "深证100R";
		if (code == "399006") return "创业板指";
		if (code == "399106") return "深证综指";
	}
	else if (exchange == QSE_GZ)
	{
		if (code == "899050") return "北证50";
	}

	return QString();
}

template <typename IDataT>
QString resolveIndexNameFromCommodityList(IDataT* pIData, unsigned char exchange, const QString& code)
{
	if (nullptr == pIData) {
		return QString();
	}

	tagGDCommListDataParam commListCount = { 0 };
	commListCount.Exchange = exchange;
	commListCount.Group = QSG_INDEX;
	if (pIData->GetDataCount(MAKEWORD(MGD_COMMODITYLIST, CGD_BYEXCHANGE), (void*)&commListCount) < 0 || commListCount.Count <= 0) {
		return QString();
	}

	tagGDCommListDataParam commListData = { 0 };
	commListData.Count = commListCount.Count;
	commListData.pCommodityList = new BLKCOMMPTR[commListData.Count + 1];
	commListData.Exchange = exchange;
	commListData.Group = QSG_INDEX;
	if (nullptr == commListData.pCommodityList) {
		return QString();
	}

	QString name;
	if (pIData->GetData(MAKEWORD(MGD_COMMODITYLIST, CGD_BYEXCHANGE), (void*)&commListData) >= 0) {
		for (int i = 0; i < commListData.Count; ++i) {
			if (QString(commListData.pCommodityList[i].Commodity.Code) == code) {
				FIELD_PARAM fieldParam;
				memset(&fieldParam, 0, sizeof(FIELD_PARAM));
				fieldParam.wFieldID = IDF_COMMODITY_NAME;
				pIData->GetFieldValue(&commListData.pCommodityList[i].Commodity, 1, &fieldParam, 1);
				name = QString::fromWCharArray(fieldParam.szValue);
				break;
			}
		}
	}

	delete[] commListData.pCommodityList;
	return name;
}

}

CQLIndexBar::CQLIndexBar(CFunctionObj *)
	: CQBaseView((CFunctionObj *)NULL)
{
	setAttribute(Qt::WA_StyledBackground, true);
	setObjectName("StatusIndexBar");
	this->setFocusPolicy(Qt::NoFocus);
	this->setMouseTracking(true);

	m_nLastHoverIndex = -1;
	m_nHoverStartTime = 0;
	m_timerChangeIndex = new QTimer(this);
	connect(m_timerChangeIndex, &QTimer::timeout, this, &CQLIndexBar::switchNextIndexPage);
}

CQLIndexBar::~CQLIndexBar()
{
	if (m_pTrend != NULL)
	{
		delete m_pTrend;
		m_pTrend = NULL;
	}
}

int CQLIndexBar::StartUp(tagObjStartup *param)
{
	Q_UNUSED(param)

	//注册到exe的工具条
	m_ViewBG = QCOLOR_QT_STATUSBAR_BACKGROUND_ALL_IN_ONE;

	IMainModualFuncs *IMainExe;

	if (QL_ERR_OK != QlGetInterface(0, (void **)&IMainExe))
	{
		return 0;
	}

	IMainExe->pStatusbarFuncs->AddStatusBar(IDD_MARKET_MODULE, L"INDEXBAR", this);

	InitIndex();

	InitIndexData();

	ReLayout();
	RestartIndexTimer();

	return QL_ERR_OK;
}

int CQLIndexBar::OnDataPrepared(const void *pParam)
{
	//对数据做过滤
	tagPrepairDataInfo *pPrepairDataInfo = (tagPrepairDataInfo *)pParam;

	if (pPrepairDataInfo->btDataType == QDT_NET_MESSAGE)
	{
		tagSimExchStatusChnInfo ExchStatusChnInfo;
		memset(&ExchStatusChnInfo, 0, sizeof(ExchStatusChnInfo));

		if (GetSimExchStatusChnInfo(&ExchStatusChnInfo, pPrepairDataInfo))
		{
			if (ExchStatusChnInfo.ConStatus == DATA_STATUS_CONN
			        && (ExchStatusChnInfo.Exchange == QSE_SHANGHAI
			            || ExchStatusChnInfo.Exchange == QSE_SHENZHEN
			            || ExchStatusChnInfo.Exchange == QSE_GZ)
			   )
			{
				RequestInitData(ExchStatusChnInfo.Exchange);
			}
		}

		return QL_ERR_OK;
	}

	//请求数据
	if (pPrepairDataInfo->btDataType == QDT_STOCK_MARKET)
	{
		for (unsigned int i = 0; i < (unsigned int)m_vecCom.size(); i++)
		{
			if (strcmp(pPrepairDataInfo->Commodity.Code, m_vecCom[i].comm.Code) == 0
				&& pPrepairDataInfo->Commodity.Exchange == m_vecCom[i].comm.Exchange)
			{
				update();
			}
		}
	}

	CQPopupTrendView *pTrend = GetTrendDlg();

	if (pTrend)
	{
		if (pTrend->isVisible())
		{
			pTrend->OnDataPrepared(pParam);
		}
	}

	return QL_ERR_OK;
}

void CQLIndexBar::InitIndex()
{
	ReloadIndexConfig();

	//增加附加的指数，不需要显示
	IndexCom Commodity = { 0 };
	memset(&Commodity, 0, sizeof(IndexCom));
	Commodity.comm.Group = QSG_INDEX;
	Commodity.comm.Exchange = QSE_GZ;
	strcpy(Commodity.comm.Code, "899001");
	m_vecAddCom.push_back(Commodity);
}

// 构造一个指数配置项，统一设置指数分组、市场、代码和显示名称。
void CQLIndexBar::appendIndex(IndexCom& commodity, unsigned char exchange, const char* code, const wchar_t* name)
{
	memset(&commodity, 0, sizeof(IndexCom));
	commodity.comm.Group = QSG_INDEX;
	commodity.comm.Exchange = exchange;
	strcpy(commodity.comm.Code, code);
	_tcsncpyex(commodity.name, name);
}

// 从用户配置读取指定栏位、指定序号的指数。
// 配置格式为 STATUSVIEW/IndexCol{col}_Ex_Code_{row}=市场.代码，
// 名称优先从行情数据解析，其次使用保存时写入的 IndexCol{col}_Ex_Name_{row}，最后使用本地默认名称兜底。
// 该函数是底部指数栏恢复“用户最后一次自定义内容”的最小读取单元。
bool CQLIndexBar::loadIndexFromConfig(IndexCom& commodity, int col, int row)
{
	wchar_t key[32] = { 0 };
	swprintf(key, _countof(key), L"IndexCol%d_Ex_Code_%d", col, row);

	wchar_t value[64] = { 0 };
	GetLongString(L"STATUSVIEW", key, L"", value, _countof(value), CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
	QString setting = QString::fromWCharArray(value);
	if (setting.isEmpty()) {
		return false;
	}

	wchar_t nameKey[32] = { 0 };
	swprintf(nameKey, _countof(nameKey), L"IndexCol%d_Ex_Name_%d", col, row);
	wchar_t nameValue[64] = { 0 };
	GetLongString(L"STATUSVIEW", nameKey, L"", nameValue, _countof(nameValue), CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
	QString savedName = QString::fromWCharArray(nameValue);

	const int pos = setting.indexOf(".");
	if (pos <= 0) {
		return false;
	}

	const int exchange = setting.left(pos).toInt();
	const QString code = setting.mid(pos + 1);
	if (exchange < 0 || code.isEmpty()) {
		return false;
	}

	memset(&commodity, 0, sizeof(IndexCom));
	commodity.comm.Group = QSG_INDEX;
	commodity.comm.Exchange = static_cast<unsigned char>(exchange);
	strcpy(commodity.comm.Code, code.toUtf8().constData());

	QString name;
	if (m_pIData && m_pIData->ConvertCommodityFromCodeA(&commodity.comm, code.toUtf8().constData())) {
		FIELD_PARAM fieldParam;
		memset(&fieldParam, 0, sizeof(FIELD_PARAM));
		fieldParam.wFieldID = IDF_COMMODITY_NAME;
		m_pIData->GetFieldValue(&commodity.comm, 1, &fieldParam, 1);
		name = QString::fromWCharArray(fieldParam.szValue);
	}
	if (name.isEmpty() || name == code) {
		name = savedName;
	}
	if (name.isEmpty() || name == code) {
		name = resolveIndexNameFromCommodityList(m_pIData, commodity.comm.Exchange, code);
	}
	if (name.isEmpty() || name == code) {
		name = knownIndexName(commodity.comm.Exchange, code);
	}
	if (name.isEmpty()) {
		name = code;
	}
	_tcsncpyex(commodity.name, name.toStdWString().c_str());
	return true;
}

// 重新加载底部指数栏配置。
// 有用户配置时使用用户最后一次保存的四栏内容，保证重启后仍显示最后一次自定义结果。
// 若用户配置完全为空，通常对应首次安装或卸载重装后无旧配置，回退到默认四个指数：
// 上证指数000001、深证成指399001、创业板指399006、北证50 899050。
// 如果只有部分栏位为空，则只对空栏位补默认指数，避免底部状态栏出现空白区域。
void CQLIndexBar::ReloadIndexConfig()
{
	m_vecCom.clear();
	m_vecIndexCols.clear();
	m_vecCurShowIndex.clear();

	const int colCount = 4;

	for (int col = 1; col <= colCount; ++col) {
		QVector<IndexComref> column;
		for (int row = 1; row <= 3; ++row) {
			IndexCom item;
			if (loadIndexFromConfig(item, col, row)) {
				column.push_back(item);
			}
		}
		m_vecIndexCols.push_back(column);
	}

	bool hasConfig = false;
	for (const auto& column : m_vecIndexCols) {
		if (!column.isEmpty()) {
			hasConfig = true;
			break;
		}
	}

	if (!hasConfig) {
		m_vecIndexCols.clear();
		IndexCom item;
		appendIndex(item, QSE_SHANGHAI, "000001", L"上证指数");
		m_vecIndexCols.push_back(QVector<IndexComref>{ item });
		appendIndex(item, QSE_SHENZHEN, "399001", L"深证成指");
		m_vecIndexCols.push_back(QVector<IndexComref>{ item });
		appendIndex(item, QSE_SHENZHEN, "399006", L"创业板指");
		m_vecIndexCols.push_back(QVector<IndexComref>{ item });
		appendIndex(item, QSE_GZ, "899050", L"北证50");
		m_vecIndexCols.push_back(QVector<IndexComref>{ item });
	}
	else
	{
		for (int col = 0; col < m_vecIndexCols.size(); ++col)
		{
			if (!m_vecIndexCols[col].isEmpty())
			{
				continue;
			}

			IndexCom item;
			if (col == 0)
			{
				appendIndex(item, QSE_SHANGHAI, "000001", L"上证指数");
			}
			else if (col == 1)
			{
				appendIndex(item, QSE_SHENZHEN, "399001", L"深证成指");
			}
			else if (col == 2)
			{
				appendIndex(item, QSE_SHENZHEN, "399006", L"创业板指");
			}
			else
			{
				appendIndex(item, QSE_GZ, "899050", L"北证50");
			}
			m_vecIndexCols[col].push_back(item);
		}
	}

	m_vecCurShowIndex.resize(m_vecIndexCols.size());
	for (int i = 0; i < m_vecCurShowIndex.size(); ++i) {
		m_vecCurShowIndex[i] = 0;
	}
	rebuildShowIndexes();
}

// 根据每栏指数数量决定是否启动滚动翻页。
// 默认四栏每栏只有 1 个指数，因此不会启动定时器，也就不会滚动翻页。
// 只有任意一栏配置了 2 个及以上指数时，才按 STATUSVIEW/AlternateTime 周期轮播。
void CQLIndexBar::RestartIndexTimer()
{
	if (!m_timerChangeIndex) {
		return;
	}

	int interval = GetLongInt(L"STATUSVIEW", L"AlternateTime", 10, CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
	if (interval < 3 || interval > 300) {
		interval = 10;
	}

	bool needTimer = false;
	for (const auto& column : m_vecIndexCols) {
		if (column.size() > 1) {
			needTimer = true;
			break;
		}
	}

	m_timerChangeIndex->stop();
	if (needTimer) {
		m_timerChangeIndex->start(interval * 1000);
	}
}

// 根据每栏当前轮播下标生成实际显示列表。
// m_vecIndexCols 保存每栏全部候选指数，m_vecCom 只保存当前界面正在显示的指数。
// 当默认配置每栏只有一个指数时，m_vecCom 始终是默认四个指数，不发生翻页变化。
void CQLIndexBar::rebuildShowIndexes()
{
	m_vecCom.clear();
	for (int i = 0; i < m_vecIndexCols.size(); ++i) {
		if (m_vecIndexCols[i].isEmpty()) {
			continue;
		}
		int cur = (i < m_vecCurShowIndex.size()) ? m_vecCurShowIndex[i] : 0;
		if (cur < 0 || cur >= m_vecIndexCols[i].size()) {
			cur = 0;
		}
		m_vecCom.push_back(m_vecIndexCols[i][cur]);
	}
}

int CQLIndexBar::GetParam(unsigned int ulID, void *pParam)
{
	int ret = QL_ERR_OK;

	switch (ulID)
	{
	case IDOBJP_PUSHCOMMLST:
		{
			tagPushCommListParam *pPushCommListParam = (tagPushCommListParam *)pParam;

			if (pPushCommListParam != NULL)
			{
				if (pPushCommListParam->CommCount > pPushCommListParam->RealCount)
				{
					unsigned int i;

					for (i = 0; pPushCommListParam->CommCount > pPushCommListParam->RealCount && i < (unsigned int)m_vecCom.size(); i++)
					{
						CQPopupTrendView *pTrend = GetTrendDlg();

						if (pTrend && pTrend->isVisible() && m_nCurIndex == i)
						{
							pPushCommListParam->CommList[pPushCommListParam->RealCount].Type = APPLYTYPE_NORMAL;
						}
						else
						{
							pPushCommListParam->CommList[pPushCommListParam->RealCount].Type = APPLYTYPE_SIMPLE;
						}

						pPushCommListParam->CommList[pPushCommListParam->RealCount].Exchange = m_vecCom[i].comm.Exchange;
						memcpy(pPushCommListParam->CommList[pPushCommListParam->RealCount].Code, m_vecCom[i].comm.Code, sizeof(m_vecCom[i].comm.Code));
						pPushCommListParam->RealCount++;
					}

					for (i = 0; pPushCommListParam->CommCount > pPushCommListParam->RealCount && i < (unsigned int)m_vecAddCom.size(); i++)
					{
						pPushCommListParam->CommList[pPushCommListParam->RealCount].Type = APPLYTYPE_SIMPLE;
						pPushCommListParam->CommList[pPushCommListParam->RealCount].Exchange = m_vecAddCom[i].comm.Exchange;
						memcpy(pPushCommListParam->CommList[pPushCommListParam->RealCount].Code, m_vecAddCom[i].comm.Code, sizeof(m_vecAddCom[i].comm.Code));
						pPushCommListParam->RealCount++;
					}
				}
				else
				{
					ret = QL_ERR_UNKNOWN;
				}
			}
		}
		break;

	default:
		return CQBaseView::GetParam(ulID, pParam);
	}

	return ret;
}

void CQLIndexBar::RequestInitData(unsigned char ex)
{
	uint64_t uID = MAKEWORD64(0, IID_INDEXBAR_MODULE);
	unsigned int i;

	if (NULL != m_pIData)
	{
		for (i = 0; i < (unsigned int)m_vecCom.size(); i++)
		{
			if (m_vecCom[i].comm.Exchange != ex)
				continue;

			tagPDCmdtApDyn PDCmdtApDyn;
			memset(&PDCmdtApDyn, 0, sizeof(tagPDCmdtApDyn));
			unsigned short iFieldList[] = { IDF_NOW, IDF_DELTA, IDF_DELTA_PERCENT, IDF_AMOUNT };
			PDCmdtApDyn.pFields = iFieldList;
			PDCmdtApDyn.FieldCount = sizeof(iFieldList) / sizeof(unsigned short);
			PDCmdtApDyn.Count = 1;
			PDCmdtApDyn.pCommoditys = &m_vecCom[i].comm;
			m_pIData->PrepareData(MAKEWORD(MPD_DYNAMIC, CPD_AP_DYN_DATA_SOMECOMM), (void *)&PDCmdtApDyn, uID);
		}

		//为了显示强弱度，默认让一些指数一直更新数据
		for (i = 0; i < (unsigned int)m_vecAddCom.size(); i++)
		{
			if (m_vecAddCom[i].comm.Exchange != ex)
				continue;

			tagPDCmdtApDyn PDCmdtApDyn;
			memset(&PDCmdtApDyn, 0, sizeof(tagPDCmdtApDyn));
			unsigned short iFieldList[] = { IDF_NOW, IDF_DELTA, IDF_DELTA_PERCENT, IDF_AMOUNT };
			PDCmdtApDyn.pFields = iFieldList;
			PDCmdtApDyn.FieldCount = sizeof(iFieldList) / sizeof(unsigned short);
			PDCmdtApDyn.Count = 1;
			PDCmdtApDyn.pCommoditys = &m_vecAddCom[i].comm;
			m_pIData->PrepareData(MAKEWORD(MPD_DYNAMIC, CPD_AP_DYN_DATA_SOMECOMM), (void *)&PDCmdtApDyn, uID);
		}
	}
}

//CBaseView的虚函数
void CQLIndexBar::DrawView(QPainter *painter)
{
	unsigned int i = 0;

/*	bool bDraw = false;
	for (i; i < (unsigned int)m_vecCom.size(); i++)
	{
		// 先取数据
		m_pICalc->CalcFieldString(&(m_vecCom[i].comm), 1, m_field, 4, m_WorkTabParam.szName);

		if (m_IndexPrice[i] && m_IndexPrice[i]->text().compare(m_field[0].szValue)
			|| m_IndexDela[i] && m_IndexDela[i]->text().compare(m_field[1].szValue)
			|| m_IndexDelaPercent[i] && m_IndexDelaPercent[i]->text().compare(m_field[2].szValue)
			|| m_IndexAmount[i] && m_IndexAmount[i]->text().compare(m_field[3].szValue)
			)
		{
			bDraw = true;
			break;
		}
	}

	if (!bDraw)
	{
		return;
	}

	qInfo("CQLIndexBar::DrawView");
*/
	QRect rect = this->contentsRect();
	QString str = this->metaObject()->className();

	painter->setBrush(QBrush(m_ViewBG));
	painter->drawRect(rect);

	for (i = 0; i < (unsigned int)m_vecCom.size(); i++)
	{
		// 先取数据
		m_pICalc->CalcFieldString(&(m_vecCom[i].comm), 1, m_field, 4, m_WorkTabParam.szName);
		
		// 名称
		m_IndexName[i]->setText(QString::fromWCharArray(m_vecCom[i].name));
		
		// 现价
		QPalette palPrice = m_IndexPrice[i]->palette();
		palPrice.setColor(QPalette::WindowText,
			QColor((m_field[0].clFontColor >> 16) & 0xFF,
			(m_field[0].clFontColor >> 8) & 0xFF,
				m_field[0].clFontColor & 0xFF)
		);
		m_IndexPrice[i]->setPalette(palPrice);
		m_IndexPrice[i]->setText(QString::fromWCharArray(m_field[0].szValue));
		// 涨跌值
		QPalette palDelta = m_IndexDela[i]->palette();
		palDelta.setColor(QPalette::WindowText,
			QColor((m_field[1].clFontColor >> 16) & 0xFF,
			(m_field[1].clFontColor >> 8) & 0xFF,
				m_field[1].clFontColor & 0xFF)
		);
		m_IndexDela[i]->setPalette(palDelta);
		m_IndexDela[i]->setText(QString::fromWCharArray(m_field[1].szValue));
		// 涨跌幅度%
		QPalette palDeltaPer = m_IndexDelaPercent[i]->palette();
		palDeltaPer.setColor(QPalette::WindowText,
			QColor((m_field[2].clFontColor >> 16) & 0xFF,
			(m_field[2].clFontColor >> 8) & 0xFF,
				m_field[2].clFontColor & 0xFF)
		);
		m_IndexDelaPercent[i]->setPalette(palDeltaPer);
		m_IndexDelaPercent[i]->setText(QString::fromWCharArray(m_field[2].szValue));
		// 总量
		QPalette pal = m_IndexAmount[i]->palette();
		pal.setColor(QPalette::WindowText, 
				QColor((m_field[3].clFontColor >> 16) & 0xFF, 
						(m_field[3].clFontColor >> 8) & 0xFF,
						m_field[3].clFontColor & 0xFF)
					);
		m_IndexAmount[i]->setPalette(pal);
		m_IndexAmount[i]->setText(QString::fromWCharArray(m_field[3].szValue));
	}
}

void CQLIndexBar::InitIndexData()
{
	memset(m_field, 0, sizeof(FIELD_STRPARAM) * 4);

	// 现价
	m_field[0].wFieldID = IDF_NOW;
	m_field[0].bCalculated = false;
	m_field[0].btUseBy = UB_RIGHT_PANEL;
	// 涨跌值
	m_field[1].wFieldID = IDF_DELTA;
	m_field[1].bCalculated = false;
	m_field[1].btUseBy = UB_RIGHT_PANEL;
	// 涨跌幅
	m_field[2].wFieldID = IDF_DELTA_PERCENT;
	m_field[2].bCalculated = false;
	m_field[2].btUseBy = UB_RIGHT_PANEL;
	// 成交量
	m_field[3].wFieldID = IDF_AMOUNT;
	m_field[3].bCalculated = false;
	m_field[3].btUseBy = UB_RIGHT_PANEL;
}

void CQLIndexBar::ReLayout()
{
	QLayoutItem *child = nullptr;

	if (m_layout != nullptr)
	{
		while ((child = m_layout->takeAt(0)) != nullptr)
		{
			delete child->widget(); // 删除小部件
			delete child;           // 删除布局项
		}
		delete m_layout;
		m_layout = nullptr;
	}

	for (int j = 0; j < 4; ++j)
	{
		m_IndexColumnWidget[j] = nullptr;
		m_IndexName[j] = nullptr;
		m_IndexPrice[j] = nullptr;
		m_IndexDela[j] = nullptr;
		m_IndexDelaPercent[j] = nullptr;
		m_IndexAmount[j] = nullptr;
	}

	unsigned int i = 0;
	m_layout = new QHBoxLayout(this);
	m_layout->setContentsMargins(12, 0, 12, 4); // 左, 上, 右, 下
	m_layout->setSpacing(10);
	
	for (i; i < (unsigned int)m_vecCom.size(); i++)
	{
		QWidget* columnWidget = new QWidget(this);
		columnWidget->setObjectName("IndexBarColumn");
		columnWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
		columnWidget->setMouseTracking(true);
		QHBoxLayout* columnLayout = new QHBoxLayout(columnWidget);
		columnLayout->setContentsMargins(0, 0, 0, 0);
		columnLayout->setSpacing(10);
		m_IndexColumnWidget[i] = columnWidget;

		// 名称
		m_IndexName[i] = new QLabel(QString::fromWCharArray(m_vecCom[i].name), columnWidget);
		m_IndexName[i]->setObjectName("IndexBarNameLabel");
		m_IndexName[i]->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
		m_IndexName[i]->setAlignment(Qt::AlignLeft /*| Qt::AlignTop*/);
		m_IndexName[i]->setContentsMargins(0, 0, 0, 0);
		m_IndexName[i]->setMouseTracking(true);
		m_IndexName[i]->setText("--");
		columnLayout->addWidget(m_IndexName[i]);
		// 现价
		m_IndexPrice[i] = new DynamicColorLabel(QString::fromWCharArray(m_field[0].szValue), columnWidget);
		m_IndexPrice[i]->setObjectName("IndexBarDynamicColorLabel");
		m_IndexPrice[i]->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
		m_IndexPrice[i]->setMouseTracking(true);
		m_IndexPrice[i]->setText("--");
		columnLayout->addWidget(m_IndexPrice[i]);
		// 涨跌幅
		m_IndexDelaPercent[i] = new DynamicColorLabel(QString::fromWCharArray(m_field[2].szValue), columnWidget);
		m_IndexDelaPercent[i]->setObjectName("IndexBarDynamicColorLabel");
		m_IndexDelaPercent[i]->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
		m_IndexDelaPercent[i]->setMouseTracking(true);
		m_IndexDelaPercent[i]->setText("--");
		columnLayout->addWidget(m_IndexDelaPercent[i]);
		// 涨跌值
		m_IndexDela[i] = new DynamicColorLabel(QString::fromWCharArray(m_field[1].szValue), columnWidget);
		m_IndexDela[i]->setObjectName("IndexBarDynamicColorLabel");
		m_IndexDela[i]->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
		m_IndexDela[i]->setMouseTracking(true);
		m_IndexDela[i]->setText("--");
		columnLayout->addWidget(m_IndexDela[i]);
		// 成交量
		m_IndexAmount[i] = new QLabel(QString::fromWCharArray(m_field[3].szValue), columnWidget);
		m_IndexAmount[i]->setObjectName("IndexBarTriangleLabel");
		m_IndexAmount[i]->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
		m_IndexAmount[i]->setMouseTracking(true);
		m_IndexAmount[i]->setText("--");
		columnLayout->addWidget(m_IndexAmount[i]);

		m_layout->addWidget(columnWidget);

		if (i != m_vecCom.size() - 1)
		{
			QLabel *separator = new QLabel(this);
			separator->setObjectName("vSeparator");
			separator->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
			separator->setFixedSize(44, 20);

			//将分隔符插入到QVBoxLayout中
			m_layout->addWidget(separator);
		}
		else
		{
			m_layout->addStretch();
		}
	}

	setLayout(m_layout);
}

int CQLIndexBar::hitTestIndex(const QPoint& pt) const
{
	for (int i = 0; i < static_cast<int>(m_vecCom.size()) && i < 4; ++i)
	{
		if (m_IndexColumnWidget[i] && m_IndexColumnWidget[i]->geometry().contains(pt))
		{
			return i;
		}
	}
	return -1;
}

// 快捷指数弹框内展示的固定候选指数列表。
QVector<CQLIndexBar::IndexComref> CQLIndexBar::quickIndexItems() const
{
	QVector<IndexComref> items;
	IndexCom item;
	CQLIndexBar* self = const_cast<CQLIndexBar*>(this);
	self->appendIndex(item, QSE_SHANGHAI, "000001", L"上证指数");
	items.push_back(item);
	self->appendIndex(item, QSE_SHENZHEN, "399001", L"深证成指");
	items.push_back(item);
	self->appendIndex(item, QSE_SHANGHAI, "000300", L"沪深300");
	items.push_back(item);
	self->appendIndex(item, QSE_SHANGHAI, "000688", L"科创50");
	items.push_back(item);
	self->appendIndex(item, QSE_SHENZHEN, "399006", L"创业板指");
	items.push_back(item);
	self->appendIndex(item, QSE_SHANGHAI, "000010", L"上证180");
	items.push_back(item);
	self->appendIndex(item, QSE_SHANGHAI, "000016", L"上证50");
	items.push_back(item);
	self->appendIndex(item, QSE_SHANGHAI, "000046", L"上证中小");
	items.push_back(item);
	self->appendIndex(item, QSE_SHENZHEN, "399004", L"深证100R");
	items.push_back(item);
	self->appendIndex(item, QSE_SHENZHEN, "399106", L"深证综指");
	items.push_back(item);
	self->appendIndex(item, QSE_GZ, "899050", L"北证50");
	items.push_back(item);
	return items;
}

// 将快捷弹框选择结果写回指定栏位，并保留其他栏位原配置。
// 每栏最多写入 3 个指数，配置写入用户配置区 CUSTOM_CONFIG_USRCFG_VIEW。
// 写入后底部指数栏会收到配置变化通知，重新加载并显示用户最后一次自定义结果。
void CQLIndexBar::writeQuickIndexConfig(const QVector<IndexComref>& indexes, int targetColumn)
{
	const int count = qBound(1, indexes.size(), 3);
	targetColumn = qBound(1, targetColumn, 4);
	WriteLongInt(L"STATUSVIEW", L"IndexColCount", 4, CUSTOM_CONFIG_USRCFG_VIEW, nullptr);

	QVector<QVector<IndexComref>> columns = m_vecIndexCols;
	while (columns.size() < 4)
	{
		columns.push_back(QVector<IndexComref>());
	}
	columns.resize(4);
	columns[targetColumn - 1] = indexes.mid(0, count);
	for (int col = 0; col < columns.size(); ++col)
	{
		if (!columns[col].isEmpty())
		{
			continue;
		}

		IndexCom item;
		if (col == 0)
		{
			appendIndex(item, QSE_SHANGHAI, "000001", L"上证指数");
		}
		else if (col == 1)
		{
			appendIndex(item, QSE_SHENZHEN, "399001", L"深证成指");
		}
		else if (col == 2)
		{
			appendIndex(item, QSE_SHENZHEN, "399006", L"创业板指");
		}
		else
		{
			appendIndex(item, QSE_GZ, "899050", L"北证50");
		}
		columns[col].push_back(item);
	}

	for (int col = 1; col <= 4; ++col)
	{
		for (int row = 1; row <= 3; ++row)
		{
			wchar_t key[32] = { 0 };
			swprintf(key, _countof(key), L"IndexCol%d_Ex_Code_%d", col, row);
			wchar_t nameKey[32] = { 0 };
			swprintf(nameKey, _countof(nameKey), L"IndexCol%d_Ex_Name_%d", col, row);
			if (row <= columns[col - 1].size())
			{
				const IndexComref& item = columns[col - 1][row - 1];
				QString value = QString("%1.%2").arg(item.comm.Exchange).arg(item.comm.Code);
				QString name = QString::fromWCharArray(item.name);
				WriteLongString(L"STATUSVIEW", key, value.toStdWString().c_str(), CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
				WriteLongString(L"STATUSVIEW", nameKey, name.toStdWString().c_str(), CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
			}
			else
			{
				WriteLongString(L"STATUSVIEW", key, L"", CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
				WriteLongString(L"STATUSVIEW", nameKey, L"", CUSTOM_CONFIG_USRCFG_VIEW, nullptr);
			}
		}
	}

	IMainModualFuncs* pIMainExe = nullptr;
	if (QL_ERR_OK == QlGetInterface(0, (void**)&pIMainExe))
	{
		pIMainExe->pMessageFuns->pPostCrossthreadMessage(QM_COMMAND, ID_COMMOND_CONFIGERCHANGED, ID_COMMAND_STATUSBAR_INDEXSET);
	}
}

// 打开完整“指数设置”弹框。
// 弹框保存后会写入 STATUSVIEW 指数配置；关闭后这里重新加载配置、布局和行情数据，
// 使底部指数栏立即显示用户刚刚自定义的内容。
void CQLIndexBar::showOtherIndexDialog()
{
	Configtool::ExecStatusBarIndexSetDlg(this);
	ReloadIndexConfig();
	ReLayout();
	RestartIndexTimer();
	requestAllIndexData();
	update();
}

// 请求当前底部指数栏涉及市场的行情数据，配置变化后用于刷新显示值。
void CQLIndexBar::requestAllIndexData()
{
	RequestInitData(QSE_SHANGHAI);
	RequestInitData(QSE_SHENZHEN);
	RequestInitData(QSE_GZ);
	RequestInitData(QSE_SK);
	RequestInitData(QSE_ZK);
}

// 定时切换每栏当前显示的指数。
// 只有 RestartIndexTimer 判断存在多指数栏位时才会启动该定时器。
// 因此卸载重装后的默认四个单指数栏不会进入这里滚动翻页。
void CQLIndexBar::switchNextIndexPage()
{
	bool changed = false;
	for (int i = 0; i < m_vecIndexCols.size(); ++i) {
		if (m_vecIndexCols[i].size() <= 1) {
			continue;
		}
		m_vecCurShowIndex[i]++;
		if (m_vecCurShowIndex[i] >= m_vecIndexCols[i].size()) {
			m_vecCurShowIndex[i] = 0;
		}
		changed = true;
	}

	if (!changed) {
		return;
	}

	rebuildShowIndexes();
	ReLayout();
	requestAllIndexData();
	update();
}

CQPopupTrendView *CQLIndexBar::GetTrendDlg()
{
	if (m_pTrend == nullptr)
	{
		m_pTrend = new CQPopupTrendView(this, this);
		m_pTrend->SetParent(this);

		QRect boxRect = {0, 0, 412, 232};

		tagObjStartup ObjStartup;
		memset(&ObjStartup, 0, sizeof(tagObjStartup));
		ObjStartup.hWnd = this;
		ObjStartup.rc = boxRect;
		m_pTrend->StartUp(&ObjStartup);

		return m_pTrend;
	}

	return m_pTrend;
}

void CQLIndexBar::resizeEvent(QResizeEvent *event)
{
	CQBaseView::resizeEvent(event);
}

void CQLIndexBar::paintEvent(QPaintEvent *event)
{
	Q_UNUSED(event)

	QPainter painter(this);

	UpdateBitmapBuf();

	painter.drawPixmap(0, 0, *(m_PaintInfo.m_pPitmapBuf));
}

void CQLIndexBar::mouseDoubleClickEvent(QMouseEvent *event)
{
	int index = hitTestIndex(event->pos());

	if (index != -1 && index < static_cast<int>(m_vecCom.size()))
	{
	}
}

void CQLIndexBar::keyPressEvent(QKeyEvent *keyEvent)
{
	keyEvent->ignore();
}

void CQLIndexBar::mousePressEvent(QMouseEvent *event)
{
	if (event->button() == Qt::RightButton)
	{
		event->ignore();
		return;
	}

	// 先关闭智能键盘
	IMarketIntra *pIMainMarket = nullptr;

	if (QL_ERR_OK != QlGetInterface(IDD_MARKET_MODULE, (void **)&pIMainMarket))
	{
		return;
	}

	if (pIMainMarket)
	{
		pIMainMarket->pWindowsFuncs->pCloseInterKeyModule();
	}

	// 再做自己的事
	QPoint pt = event->pos();
	int index = hitTestIndex(pt);

	if (index != -1 && index < static_cast<int>(m_vecCom.size()))
	{
		tagCommParam commParam;
		commParam.iSize = sizeof(tagCommParam);
		commParam.Comm = m_vecCom[index].comm;

		TCHAR buff[]{ L"null" };	//传到容器,如果是底部指数栏点击跳转到指数走势界面,也隐藏一二级导航栏菜单

		CComboParamParser comboParam;
		comboParam.AddParam(IDOBJP_COMM, &commParam);
		comboParam.AddParam(IDOBJP_SKB_CHAR,buff);

		m_pIMainMarket->pWindowsFuncs->pPostMessage(WM_QL_GOTOVIEW, (WPARAM)(comboParam.GetComboParam()), (LPARAM)L"TREND");
	}
}

void CQLIndexBar::mouseMoveEvent(QMouseEvent *event)
{
	QPoint pt = event->pos();
	QRect rcWnd = this->geometry();
	int index = hitTestIndex(pt);

	qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

	if (index != -1 && index < (int)(m_vecCom.size()))
	{
		if (index != m_nLastHoverIndex)
		{
			m_nLastHoverIndex = index;
			m_nHoverStartTime = currentTime;
		}
		else
		{
			qint64 stayTime = currentTime - m_nHoverStartTime;

			if (stayTime >= 125)
			{
				if (m_nCurIndex != index || m_nCurIndex == -1)
				{
					m_nCurIndex = index;

					tagCommParam commParam;
					commParam.iSize = sizeof(tagCommParam);
					commParam.Comm = m_vecCom[index].comm;

					CQPopupTrendView *pTrend = GetTrendDlg();

					if (pTrend)
					{
						QPoint pos = m_IndexColumnWidget[index] ? m_IndexColumnWidget[index]->pos() : m_IndexName[index]->mapTo(this, QPoint(0, 0));
						pos.setY(rcWnd.top());
						pos.setX(pos.x() - 8);
						QPoint globalpos = this->mapToGlobal(pos);
						QRect rc = pTrend->geometry();
						int yPos = globalpos.y() - rc.height();
						yPos = yPos < 0 ? 1 : yPos;
						globalpos.setY(yPos);

						pTrend->SetParam(IDOBJP_COMM, &commParam);
						pTrend->move(globalpos);
						pTrend->show();

						m_pIMainMarket->pWindowsFuncs->pPostMessage(WM_QL_PUSHCOMM_CHANGE, 0, 0);
					}
				}
			}
		}
	}
	else
	{
		CQPopupTrendView *pTrend = GetTrendDlg();

		if (pTrend)
		{
			pTrend->ReSetCommodity();
			pTrend->hide();
			m_pIMainMarket->pWindowsFuncs->pPostMessage(WM_QL_PUSHCOMM_CHANGE, 0, 0);
		}

		m_nCurIndex = -1;
		m_nLastHoverIndex = -1;
		m_nHoverStartTime = 0;
	}
}

void CQLIndexBar::contextMenuEvent(QContextMenuEvent* event)
{
	// 右键命中的指数区域决定本次修改写回哪一栏：第 1 个区域写 IndexCol1，第 2 个区域写 IndexCol2，依此类推。
	const int index = hitTestIndex(event->pos());
	const int targetColumn = (index >= 0 && index < 4) ? (index + 1) : 1;
	QPoint menuPos = event->globalPos();

	// 未点中具体指数区域时，只提供“指数设置”入口，避免误把快捷选择写入错误栏位。
	if (index < 0)
	{
		QMenu entryMenu(this);
		entryMenu.setObjectName("StatusIndexEntryMenu");
		entryMenu.setContentsMargins(0, 0, 0, 0);

		bool openSetting = false;
		QWidget* entryWidget = new QWidget(&entryMenu);
		entryWidget->setObjectName("StatusIndexEntryMenuWidget");
		entryWidget->setFixedSize(120, 35);

		QVBoxLayout* entryLayout = new QVBoxLayout(entryWidget);
		entryLayout->setContentsMargins(3, 3, 3, 4);
		entryLayout->setSpacing(0);

		QPushButton* settingButton = new QPushButton("指数设置", entryWidget);
		settingButton->setObjectName("StatusIndexOtherButton");
		entryLayout->addWidget(settingButton);
		connect(settingButton, &QPushButton::clicked, this, [&]() {
			openSetting = true;
			entryMenu.close();
		});

		QWidgetAction* entryAction = new QWidgetAction(&entryMenu);
		entryAction->setDefaultWidget(entryWidget);
		entryMenu.addAction(entryAction);
		entryMenu.setFixedSize(120, 35);
		entryMenu.exec(menuPos);

		if (!openSetting)
		{
			return;
		}
		showOtherIndexDialog();
		return;
	}

	QMenu menu(this);
	menu.setObjectName("StatusIndexMenu");
	menu.setContentsMargins(0, 0, 0, 0);

	QVector<IndexComref> quickItems = quickIndexItems();
	auto indexKey = [](const IndexComref& item) {
		return QString("%1.%2").arg(item.comm.Exchange).arg(item.comm.Code);
	};
	// 快捷弹框只允许勾选 quickIndexItems 中的固定候选项，完整指数选择走“其他指数”弹框。
	auto isQuickItem = [&](const IndexComref& item) {
		const QString key = indexKey(item);
		for (const IndexComref& quickItem : quickItems)
		{
			if (indexKey(quickItem) == key)
			{
				return true;
			}
		}
		return false;
	};
	QVector<IndexComref> selected;
	// 初始化当前栏位已选指数，保持弹框打开时能回显用户上一次配置。
	auto appendSelected = [&](const IndexComref& item) {
		if (!isQuickItem(item) || selected.size() >= 3)
		{
			return;
		}
		const QString key = indexKey(item);
		for (const IndexComref& selectedItem : selected)
		{
			if (indexKey(selectedItem) == key)
			{
				return;
			}
		}
		selected.push_back(item);
	};
	const int targetColumnIndex = targetColumn - 1;
	if (targetColumnIndex >= 0 && targetColumnIndex < m_vecIndexCols.size() && !m_vecIndexCols[targetColumnIndex].isEmpty())
	{
		for (const IndexComref& item : m_vecIndexCols[targetColumnIndex])
		{
			appendSelected(item);
		}
	}
	else
	{
		if (targetColumnIndex >= 0 && targetColumnIndex < static_cast<int>(m_vecCom.size()))
		{
			appendSelected(m_vecCom[targetColumnIndex]);
		}
	}
	if (selected.isEmpty() && !quickItems.isEmpty())
	{
		selected.push_back(quickItems.first());
	}

	bool changed = false;
	bool openOther = false;
	QWidget* menuWidget = new QWidget(&menu);
	menuWidget->setObjectName("StatusIndexMenuWidget");
	menuWidget->setFixedSize(120, 315);
	QVBoxLayout* menuLayout = new QVBoxLayout(menuWidget);
	menuLayout->setContentsMargins(3, 0, 3, 7);
	menuLayout->setSpacing(0);
	QVector<QPushButton*> optionButtons;
	const QIcon checkedIcon(":/Res/Skin/Res/indexbar_gouxuan.svg");
	QPixmap emptyPixmap(14, 14);
	emptyPixmap.fill(Qt::transparent);
	const QIcon emptyIcon(emptyPixmap);

	auto updateCheckBoxes = [&]() {
		for (int i = 0; i < optionButtons.size() && i < quickItems.size(); ++i)
		{
			bool checked = false;
			const QString key = indexKey(quickItems[i]);
			for (const IndexComref& selectedItem : selected)
			{
				if (indexKey(selectedItem) == key)
				{
					checked = true;
					break;
				}
			}
			optionButtons[i]->setIcon(checked ? checkedIcon : emptyIcon);
		}
	};

	for (const IndexComref& item : quickItems)
	{
		QPushButton* optionButton = new QPushButton(QString::fromWCharArray(item.name), menuWidget);
		optionButton->setObjectName("StatusIndexMenuOptionButton");
		optionButton->setIconSize(QSize(14, 14));
		menuLayout->addWidget(optionButton);
		optionButtons.push_back(optionButton);

		connect(optionButton, &QPushButton::clicked, this, [item, &selected, &changed, indexKey, updateCheckBoxes]() {
			const QString key = indexKey(item);
			int existing = -1;
			for (int i = 0; i < selected.size(); ++i)
			{
				if (indexKey(selected[i]) == key)
				{
					existing = i;
					break;
				}
			}

			if (existing < 0)
			{
				// 每个区域最多支持 3 个指数；超过时替换最末尾的一项，保证配置不会写超。
				if (selected.size() >= 3)
				{
					selected.removeAt(2);
				}
				selected.push_back(item);
				changed = true;
			}
			else
			{
				if (selected.size() <= 1)
				{
					return;
				}
				selected.removeAt(existing);
				changed = true;
			}
			updateCheckBoxes();
		});
	}
	updateCheckBoxes();

	menuLayout->addSpacing(4);
	QWidget* divider = new QWidget(menuWidget);
	divider->setObjectName("StatusIndexMenuDivider");
	divider->hide();

	QPushButton* otherButton = new QPushButton("其他指数", menuWidget);
	otherButton->setObjectName("StatusIndexOtherButton");
	otherButton->setIcon(emptyIcon);
	otherButton->setIconSize(QSize(14, 14));
	menuLayout->addWidget(otherButton);
	connect(otherButton, &QPushButton::clicked, this, [&]() {
		openOther = true;
		menu.close();
	});

	QWidgetAction* widgetAction = new QWidgetAction(&menu);
	widgetAction->setDefaultWidget(menuWidget);
	menu.addAction(widgetAction);
	menu.setFixedSize(120, 315);
	QTimer::singleShot(0, menuWidget, [menuWidget, divider, otherButton]() {
		const int dividerY = otherButton->geometry().top() - 1;
		divider->setGeometry(0, dividerY, menuWidget->width(), 1);
		divider->show();
		divider->raise();
	});
	menu.exec(menuPos);

	if (changed && !selected.isEmpty())
	{
		// 只写回右键命中的目标栏位，其他栏位保持原配置。
		writeQuickIndexConfig(selected, targetColumn);
		ReloadIndexConfig();
		ReLayout();
		RestartIndexTimer();
		requestAllIndexData();
		update();
	}

	if (openOther)
	{
		showOtherIndexDialog();
	}
}

void CQLIndexBar::leaveEvent(QEvent *event)
{
	Q_UNUSED(event)

	CQPopupTrendView *pTrend = GetTrendDlg();

	if (pTrend)
	{
		pTrend->ReSetCommodity();
		pTrend->hide();
		m_pIMainMarket->pWindowsFuncs->pPostMessage(WM_QL_PUSHCOMM_CHANGE, 0, 0);
	}

	m_nCurIndex = -1;
	m_nLastHoverIndex = -1;
	m_nHoverStartTime = 0;
}

int CQLIndexBar::QlWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == QM_COMMAND && wParam == ID_COMMOND_CONFIGERCHANGED && lParam == ID_COMMAND_STATUSBAR_INDEXSET)
	{
		// 完整设置弹框或快捷菜单改动指数配置后，统一从用户配置重新加载并刷新底部显示。
		ReloadIndexConfig();
		ReLayout();
		RestartIndexTimer();
		requestAllIndexData();
		update();
		return 1;
	}

	return CQBaseView::QlWindowProc(message, wParam, lParam);
}
