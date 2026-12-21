#include "csheetstatusbarindexset.h"
#include "ui_csheetstatusbarindexset.h"
#include <QAbstractItemView>
#include <QCursor>
#include <QEvent>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPixmap>
#include <QPushButton>
#include <QScopedValueRollback>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QSize>
#include <QStyle>
#include <QTimer>
#include <QVBoxLayout>
#include <QVariant>

#include "cmdmsgid.h"
#include "QlMsg.h"
#include "QLMatchCH.h"
#include "MarketMainModule.h"
#include "QLMainInterfaceDef.h"
#include "CSpdLog.h"
#include "../BasicFun/ql_stdafx.h"

#if defined(Q_CC_MSVC)
#pragma execution_character_set("utf-8")
#endif

#define MAX_INDEX_COUNT 3
Q_DECLARE_METATYPE(COMREF)

namespace {

enum StatusIndexOperation
{
    OperationMoveUp = 1,
    OperationMoveDown = 2,
    OperationRemove = 3
};

constexpr int kOperationButtonSize = 14;
constexpr int kOperationButtonSpacing = 6;
constexpr int kOperationButtonRightMargin = 8;

struct StatusIndexOperationButtonSpec
{
    int operation = 0;
    QString normalIconPath;
    QString highlightIconPath;
    QString disabledIconPath;
    QString tipIconPath;
    QSize tipSize;
};

// 刷新控件样式，确保运行期设置 objectName 后能够重新匹配全局 QSS。
void repolishWidget(QWidget* widget)
{
    if (nullptr == widget || nullptr == widget->style()) {
        return;
    }

    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

class StatusIndexOperationButton : public QPushButton
{
public:
    StatusIndexOperationButton(const StatusIndexOperationButtonSpec& spec, QWidget* parent = nullptr)
        : QPushButton(parent)
        , m_spec(spec)
        , m_normalIcon(spec.normalIconPath)
        , m_highlightIcon(spec.highlightIconPath)
        , m_disabledIcon(spec.disabledIconPath.isEmpty() ? spec.normalIconPath : spec.disabledIconPath)
    {
        setObjectName("sheetStatusOperationButton");
        setFlat(true);
        setFocusPolicy(Qt::NoFocus);
        setCursor(Qt::PointingHandCursor);
        setFixedSize(kOperationButtonSize, kOperationButtonSize);
        setIconSize(QSize(kOperationButtonSize, kOperationButtonSize));
        refreshIcon();
        setVisible(false);
    }

    int operation() const
    {
        return m_spec.operation;
    }

    QString tipIconPath() const
    {
        return m_spec.tipIconPath;
    }

    QSize tipSize() const
    {
        return m_spec.tipSize;
    }

    bool isOperationEnabled() const
    {
        return m_operationEnabled;
    }

    void setOperationEnabled(bool enabled)
    {
        m_operationEnabled = enabled;
        if (!m_operationEnabled) {
            m_hovered = false;
        }
        setEnabled(true);
        setCursor(enabled ? Qt::PointingHandCursor : Qt::ArrowCursor);
        refreshIcon();
    }

protected:
    void enterEvent(QEvent* event) override
    {
        if (m_operationEnabled) {
            m_hovered = true;
            refreshIcon();
        }
        QPushButton::enterEvent(event);
    }

    void leaveEvent(QEvent* event) override
    {
        m_hovered = false;
        refreshIcon();
        QPushButton::leaveEvent(event);
    }

    void mousePressEvent(QMouseEvent* event) override
    {
        if (!m_operationEnabled) {
            event->accept();
            return;
        }
        m_hovered = true;
        refreshIcon();
        QPushButton::mousePressEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent* event) override
    {
        if (!m_operationEnabled) {
            event->accept();
            return;
        }
        m_hovered = underMouse();
        refreshIcon();
        QPushButton::mouseReleaseEvent(event);
    }

private:
    void refreshIcon()
    {
        if (!m_operationEnabled) {
            setIcon(m_disabledIcon);
        } else if (m_hovered) {
            setIcon(m_highlightIcon);
        } else {
            setIcon(m_normalIcon);
        }
    }

    StatusIndexOperationButtonSpec m_spec;
    QIcon m_normalIcon;
    QIcon m_highlightIcon;
    QIcon m_disabledIcon;
    bool m_operationEnabled = true;
    bool m_hovered = false;
};

QString knownIndexName(unsigned char exchange, const QString& code)
{
    if (exchange == QSE_SHANGHAI) {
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
    } else if (exchange == QSE_SHENZHEN) {
        if (code == "399001") return "深证成指";
        if (code == "399004") return "深证100R";
        if (code == "399006") return "创业板指";
        if (code == "399106") return "深证综指";
    } else if (exchange == QSE_GZ) {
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

CSheetStatusBarIndexSet::CSheetStatusBarIndexSet(QWidget *parent)
    : CSysConfigSubBaseDlg(parent)
    , ui(new Ui::CSheetStatusBarIndexSet)
{
    ui->setupUi(this);

    auto initTableView = [&](QTableView* pTableView) {
        if (nullptr != pTableView) {
            //pTableView->setStyleSheet("QTableView{border: 1px solid #D7D7DA;}");
            pTableView->setModel(new CustomTableModel(this));
            pTableView->verticalHeader()->setVisible(false);
            pTableView->horizontalHeader()->setVisible(false);
            pTableView->setSelectionMode(QAbstractItemView::SingleSelection);
            pTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
            pTableView->setMouseTracking(true);
            pTableView->viewport()->setMouseTracking(true);
            const bool isStatusIndexTable = pTableView == ui->sheetStatus_tableView
                || pTableView == ui->sheetStatus_tableView_1
                || pTableView == ui->sheetStatus_tableView_2
                || pTableView == ui->sheetStatus_tableView_3
                || pTableView == ui->sheetStatus_tableView_4;
            const bool isAddedIndexTable = pTableView == ui->sheetStatus_tableView_1
                || pTableView == ui->sheetStatus_tableView_2
                || pTableView == ui->sheetStatus_tableView_3
                || pTableView == ui->sheetStatus_tableView_4;
            pTableView->setProperty("sheetStatusRightTable", isAddedIndexTable);
            const int rowHeight = isStatusIndexTable ? 28 : 22;
            pTableView->verticalHeader()->setMinimumSectionSize(rowHeight);
            pTableView->verticalHeader()->setMaximumSectionSize(rowHeight);
            pTableView->verticalHeader()->setDefaultSectionSize(rowHeight);
            pTableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
            pTableView->setShowGrid(false);
            pTableView->setColumnWidth(0, 60);
            pTableView->horizontalHeader()->setStretchLastSection(true);
            if (isAddedIndexTable) {
                pTableView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                pTableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
                pTableView->setAutoScroll(false);
            }
            if (pTableView == ui->sheetStatus_tableView) {
                pTableView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
                QScrollBar* pScrollBar = pTableView->verticalScrollBar();
                pScrollBar->setObjectName("CommonScrollBar");
                pScrollBar->style()->unpolish(pScrollBar);
                pScrollBar->style()->polish(pScrollBar);
                pScrollBar->update();
            }
        }
    };
    initTableView(ui->sheetStatus_tableView);
    initTableView(ui->sheetStatus_tableView_1);
    initTableView(ui->sheetStatus_tableView_2);
    initTableView(ui->sheetStatus_tableView_3);
    initTableView(ui->sheetStatus_tableView_4);

    ui->sheetStatus_pushButton_1->setProperty("direction", 0);
    ui->sheetStatus_pushButton_2->setProperty("direction", 0);
    ui->sheetStatus_pushButton_3->setProperty("direction", 0);
    ui->sheetStatus_pushButton_4->setProperty("direction", 0);

    ui->sheetStatus_label_4->setText("已添加指数");
    ui->sheetStatus_radioButton_2->setVisible(false);
    ui->sheetStatus_radioButton_3->setVisible(false);
    ui->sheetStatus_radioButton_4->setVisible(false);
    connect(ui->sheetStatus_comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(slotComboBoxCurrentIndexChanged(int)));
    ui->sheetStatus_comboBox->setEditable(true);
    ui->sheetStatus_comboBox->setInsertPolicy(QComboBox::NoInsert);
    ui->sheetStatus_comboBox->lineEdit()->setObjectName("sheetStatusComboLineEdit");
    ui->sheetStatus_comboBox->view()->setObjectName("sheetStatusComboPopupView");
    repolishWidget(ui->sheetStatus_comboBox);
    repolishWidget(ui->sheetStatus_comboBox->lineEdit());
    repolishWidget(ui->sheetStatus_comboBox->view());
    ui->sheetStatus_comboBox->lineEdit()->setPlaceholderText("请输入或选择指数");
    connect(ui->sheetStatus_comboBox->lineEdit(), &QLineEdit::textEdited, this, &CSheetStatusBarIndexSet::slotComboBoxEditTextChanged);
    connect(ui->sheetStatus_pushButton_1, &QPushButton::clicked, this, &CSheetStatusBarIndexSet::slotBtnClicked);
    connect(ui->sheetStatus_pushButton_2, &QPushButton::clicked, this, &CSheetStatusBarIndexSet::slotBtnClicked);
    connect(ui->sheetStatus_pushButton_3, &QPushButton::clicked, this, &CSheetStatusBarIndexSet::slotBtnClicked);
    connect(ui->sheetStatus_pushButton_4, &QPushButton::clicked, this, &CSheetStatusBarIndexSet::slotBtnClicked);

    ui->sheetStatus_comboBox->insertItem(0,"全部指数", QVariant(-1));
    ui->sheetStatus_comboBox->insertItem(1,"上证指数", QVariant(QSE_SHANGHAI));
    ui->sheetStatus_comboBox->insertItem(2,"深证指数", QVariant(QSE_SHENZHEN));
    ui->sheetStatus_comboBox->insertItem(3,"北证指数", QVariant(-2));
    ui->sheetStatus_comboBox->insertItem(4,"股转指数", QVariant(-3));
    ui->sheetStatus_comboBox->insertItem(5,"沪港通指数", QVariant(QSE_SK));
    ui->sheetStatus_comboBox->insertItem(6,"深港通指数",QVariant(QSE_ZK));
    ui->sheetStatus_comboBox->insertItem(7,"香港指数", QVariant(QSE_HONGKONG));
    for (int i = 0; i < ui->sheetStatus_comboBox->count(); ++i) {
        ui->sheetStatus_comboBox->setItemData(i, QSize(244, 28), Qt::SizeHintRole);
    }
    ui->sheetStatus_comboBox->setCurrentIndex(0);
    m_currentMarketId = -1;
    m_filterText.clear();
    refreshList(m_currentMarketId);
    {
        QSignalBlocker comboBlocker(ui->sheetStatus_comboBox);
        QSignalBlocker editBlocker(ui->sheetStatus_comboBox->lineEdit());
        ui->sheetStatus_comboBox->setCurrentIndex(-1);
        ui->sheetStatus_comboBox->lineEdit()->clear();
    }
    
    loadConfig();

    QTimer::singleShot(0, this, &CSheetStatusBarIndexSet::initStatusTableInteraction);
}

CSheetStatusBarIndexSet::~CSheetStatusBarIndexSet()
{
    for (QTableView* tableView : m_statusTables) {
        if (tableView && tableView->viewport()) {
            tableView->viewport()->removeEventFilter(this);
        }
    }
    m_operationButtons.clear();
    m_statusTables.clear();
    m_rightTables.clear();
    delete ui;
}

void CSheetStatusBarIndexSet::setStandaloneMode(bool standalone)
{
    if (!standalone) {
        return;
    }

    // Standalone mode embeds this settings page inside CStatusBarIndexSetDialog.
    // Keep it as a plain child widget so Esc cannot close/hide only the inner page.
    setWindowFlags(Qt::Widget);
    setMinimumSize(0, 0);
    ui->sheetStatus_checkBox->setVisible(false);
    ui->sheetStatus_label->setText("可选指数");
    ui->verticalLayoutWidget->setGeometry(12, 4, 624, 487);
    ui->verticalLayout->setContentsMargins(0, 0, 0, 0);
    ui->verticalLayout_2->setSpacing(0);
    ui->verticalLayout_2->setAlignment(Qt::AlignTop);
    ui->verticalLayout_4->setSpacing(12);
    ui->sheetStatus_intervalWidget->setMinimumHeight(45);
    ui->sheetStatus_intervalWidget->setMaximumHeight(45);
    QMargins intervalMargins = ui->horizontalLayout_3->contentsMargins();
    intervalMargins.setTop(0);
    intervalMargins.setBottom(0);
    ui->horizontalLayout_3->setContentsMargins(intervalMargins);
    if (!ui->sheetStatus_intervalWidget->property("standaloneSpacerInserted").toBool()) {
        const int intervalIndex = ui->verticalLayout->indexOf(ui->sheetStatus_intervalWidget);
        if (intervalIndex >= 0) {
            ui->verticalLayout->insertSpacing(intervalIndex, 7);
            ui->sheetStatus_intervalWidget->setProperty("standaloneSpacerInserted", true);
        }
    }
    if (!ui->sheetStatus_pushButton_1->property("standaloneShifted").toBool()) {
        QPushButton* columnButtons[] = {
            ui->sheetStatus_pushButton_1,
            ui->sheetStatus_pushButton_2,
            ui->sheetStatus_pushButton_3,
            ui->sheetStatus_pushButton_4
        };

        for (QPushButton* pButton : columnButtons) {
            ui->verticalLayout_3->removeWidget(pButton);
        }

        int insertIndex = 1;
        for (QPushButton* pButton : columnButtons) {
            QHBoxLayout* rowLayout = new QHBoxLayout;
            rowLayout->setContentsMargins(0, 0, 0, 0);
            rowLayout->setSpacing(0);
            rowLayout->addSpacing(16);
            rowLayout->addWidget(pButton);
            rowLayout->addStretch();
            ui->verticalLayout_3->insertLayout(insertIndex++, rowLayout);
            pButton->setProperty("standaloneShifted", true);
        }
    }
    ui->sheetStatus_comboBox->setMinimumHeight(0);
    ui->sheetStatus_comboBox->setMaximumHeight(QWIDGETSIZE_MAX);
    ui->sheetStatus_comboBox->setFixedSize(244, 28);
    ui->sheetStatus_tableView->setFixedSize(244, 380);
    ui->sheetStatus_label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
    ui->horizontalLayout_6->setSpacing(0);
    ui->horizontalLayout_6->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    QLayoutItem* labelItem = ui->horizontalLayout_6->takeAt(0);
    QLayoutItem* comboItem = ui->horizontalLayout_6->takeAt(0);
    if (labelItem && comboItem) {
        QVBoxLayout* availableHeaderLayout = new QVBoxLayout;
        availableHeaderLayout->setObjectName("sheetStatusAvailableHeaderLayout");
        availableHeaderLayout->setContentsMargins(0, 0, 0, 0);
        availableHeaderLayout->setSpacing(2);
        availableHeaderLayout->addItem(labelItem);
        availableHeaderLayout->addItem(comboItem);
        availableHeaderLayout->setAlignment(ui->sheetStatus_label, Qt::AlignLeft);
        availableHeaderLayout->setAlignment(ui->sheetStatus_comboBox, Qt::AlignLeft);
        ui->horizontalLayout_6->addLayout(availableHeaderLayout);
    }
}

// 将指数设置页恢复为产品默认的四个底部指数：
// 第一栏上证指数 000001、第二栏深证成指 399001、第三栏创业板指 399006、第四栏北证50 899050。
// 这里只更新弹框内表格数据，真正写入用户配置由“应用”触发 slotSave 完成。
void CSheetStatusBarIndexSet::restoreDefault()
{
    setTableDefaultIndex(ui->sheetStatus_tableView_1, QSE_SHANGHAI, "000001", "上证指数");
    setTableDefaultIndex(ui->sheetStatus_tableView_2, QSE_SHENZHEN, "399001", "深证成指");
    setTableDefaultIndex(ui->sheetStatus_tableView_3, QSE_SHENZHEN, "399006", "创业板指");
    setTableDefaultIndex(ui->sheetStatus_tableView_4, QSE_GZ, "899050", "北证50");

    clearActiveStatusRow();
    ui->sheetStatus_lineEdit->setText("10");
}

// 加载指数设置页配置。
// 先读取用户最后一次保存的四栏指数；如果某栏没有配置，loadIndexItems 会回退到对应默认指数。
// 同时读取指数滚动间隔 AlternateTime，用于底部指数栏多指数轮播时控制切换周期。
void CSheetStatusBarIndexSet::loadConfig()
{
    loadIndexItems(ui->sheetStatus_tableView_1, 1);
    loadIndexItems(ui->sheetStatus_tableView_2, 2);
    loadIndexItems(ui->sheetStatus_tableView_3, 3);
    loadIndexItems(ui->sheetStatus_tableView_4, 4);
    
	m_initSetConfig.insert("IndexColCount", "4");
    
    //指数滚动间隔
    int AlternateTime = m_pIConfig->pFileConfFuncs->GetLongInt(L"STATUSVIEW", L"AlternateTime", 10, nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
	m_initSetConfig.insert("AlternateTime", QString::number(AlternateTime));
	if (AlternateTime < 3 || AlternateTime > 300)
        AlternateTime = 10;
    ui->sheetStatus_lineEdit->setText(QString::number(AlternateTime));
    //断线精灵
    bool bShortFairy = (1 == m_pIConfig->pFileConfFuncs->GetLongInt(L"STATUSVIEW", L"ShortFairy", 1, nullptr, CUSTOM_CONFIG_USRCFG_VIEW) ? true : false);
    ui->sheetStatus_checkBox->setChecked(bShortFairy);
    if (0 == m_pIConfig->pFileConfFuncs->GetLongInt(L"EDITION", L"ShortFairy", 0, nullptr, CUSTOM_CONFIG_FRAME_USER)) {
        ui->sheetStatus_checkBox->setHidden(true);
    }
}

// 保存指数设置页配置。
// 将四栏指数按 STATUSVIEW/IndexCol{栏位}_Ex_Code_{序号} 和 IndexCol{栏位}_Ex_Name_{序号}
// 写入用户配置区 CUSTOM_CONFIG_USRCFG_VIEW，保证程序重启后继续显示用户最后一次自定义结果。
// 保存完成后发送 ID_COMMAND_STATUSBAR_INDEXSET 通知，底部指数栏收到后会重新加载配置并刷新显示。
void CSheetStatusBarIndexSet::slotSave()
{
	CSpdLog::WriteLog(LOGGER_OPERATION, LOG_LEVEL_CRITICAL, "CSheetStatusBarIndexSet::slotSave");

	m_nChangeFlg = false;

	// 
	QMap<QString, QString>	m_endSetConfig;

	// 
	auto saveIndexItem = [&](QTableView* pList, int ID, int flag) -> void {
		if (nullptr != pList) {
			CustomTableModel* pModelLeft = (CustomTableModel*)pList->model();
			for (int i = 0; i < MAX_INDEX_COUNT; i++) {
				QString codeKey("IndexCol%1_Ex_Code_%2");
				QString nameKey("IndexCol%1_Ex_Name_%2");
				QString buff("%1.%2");
				QString nameValue;
				codeKey = codeKey.arg(ID).arg(i + 1);
				nameKey = nameKey.arg(ID).arg(i + 1);
				TableItem item = pModelLeft->getItem(i);

				if (item.stockCode.isEmpty()) {
					buff = "";
				}
				else {
					COMREF comRef = item.userData.value<COMREF>();
					buff = buff.arg(comRef.Exchange).arg(comRef.Code);
					nameValue = item.stockName;
				}

				if (flag == 0)
				{
					m_endSetConfig.insert(codeKey, buff);
					m_endSetConfig.insert(nameKey, nameValue);
				}
				if (flag == 1)
				{
					m_pIConfig->pFileConfFuncs->WriteLongString(L"STATUSVIEW", codeKey.toStdWString().c_str(), buff.toStdWString().c_str(), nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
					m_pIConfig->pFileConfFuncs->WriteLongString(L"STATUSVIEW", nameKey.toStdWString().c_str(), nameValue.toStdWString().c_str(), nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
				}
			}
		}
	};

	// 1、先生成修改后的数据map
	saveIndexItem(ui->sheetStatus_tableView_1, 1, 0/*写m_endSetConfig*/);
	saveIndexItem(ui->sheetStatus_tableView_2, 2, 0);
	saveIndexItem(ui->sheetStatus_tableView_3, 3, 0);
	saveIndexItem(ui->sheetStatus_tableView_4, 4, 0);
	//
	int showIndexCount = 4;
	m_endSetConfig.insert("IndexColCount", QString::number(showIndexCount));
	//
	m_endSetConfig.insert("AlternateTime", ui->sheetStatus_lineEdit->text());

	// 2、判断数据是否有变化
	if (m_initSetConfig == m_endSetConfig)
	{
		CSpdLog::WriteLog(LOGGER_OPERATION, LOG_LEVEL_CRITICAL, "CSheetStatusBarIndexSet::slotSave end : Data-Same");
		return;
	}

	// 3、数据写文件
    //
    m_pIConfig->pFileConfFuncs->WriteLongInt(L"STATUSVIEW", L"AlternateTime", ui->sheetStatus_lineEdit->text().toInt(), nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
    m_pIConfig->pFileConfFuncs->WriteLongInt(L"STATUSVIEW", L"ShortFairy", ui->sheetStatus_checkBox->isChecked(), nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
	//
    m_pIConfig->pFileConfFuncs->WriteLongInt(L"SHORTFAIRY", L"Conditions", -1, nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
    m_pIConfig->pFileConfFuncs->WriteLongString(L"SHORTFAIRY", L"Block", L"全部", nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
	//
    m_pIConfig->pFileConfFuncs->WriteLongInt(L"STATUSVIEW", L"IndexColCount", showIndexCount, nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
    saveIndexItem(ui->sheetStatus_tableView_1, 1, 1/*写文件*/);
    saveIndexItem(ui->sheetStatus_tableView_2, 2, 1);
    saveIndexItem(ui->sheetStatus_tableView_3, 3, 1);
    saveIndexItem(ui->sheetStatus_tableView_4, 4, 1);

	// 4、发通知消息
	IMainModualFuncs* pIMainExe;
	if (QL_ERR_OK != QlGetInterface(0, (void**)&pIMainExe)){
        CSpdLog::WriteLog(LOGGER_OPERATION, LOG_LEVEL_CRITICAL, "CSheetStatusBarIndexSet::slotSave end : Interface_error");
		return;
	}
	pIMainExe->pMessageFuns->pPostCrossthreadMessage(QM_COMMAND, ID_COMMOND_CONFIGERCHANGED/*参数发生变化*/, ID_COMMAND_STATUSBAR_INDEXSET/*指数部分变化*/);
	CSpdLog::WriteLog(LOGGER_OPERATION, LOG_LEVEL_CRITICAL, "CSheetStatusBarIndexSet::slotSave end : normao");
}

// 统一处理状态表 viewport 事件，hover 只改变操作按钮目标，不改变唯一选中态。
bool CSheetStatusBarIndexSet::eventFilter(QObject* watched, QEvent* event)
{
    if (StatusIndexOperationButton* button = dynamic_cast<StatusIndexOperationButton*>(watched)) {
        switch (event->type()) {
        case QEvent::Enter:
            showOperationTip(button);
            break;
        case QEvent::MouseMove:
            showOperationTip(button);
            break;
        case QEvent::Leave:
            hideOperationTip();
            break;
        case QEvent::MouseButtonPress:
            hideOperationTip();
            break;
        default:
            break;
        }
        return CSysConfigSubBaseDlg::eventFilter(watched, event);
    }

    for (QTableView* tableView : m_statusTables) {
        if (nullptr == tableView || nullptr == tableView->viewport() || watched != tableView->viewport()) {
            continue;
        }

        switch (event->type()) {
        case QEvent::MouseMove: {
            if (isRightTable(tableView)) {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
                updateOperationButtonsForMouse(tableView, mouseEvent->pos());
            }
            break;
        }
        case QEvent::Leave:
            if (isRightTable(tableView) && !isCursorOverOperationButtons(tableView)) {
                hideOperationTip();
                restoreOperationButtonsToActiveRow();
            }
            break;
        case QEvent::Resize:
            hideOperationTip();
            if (tableView == m_operationTable) {
                updateOperationButtons(tableView);
            }
            break;
        default:
            break;
        }

        break;
    }

    return CSysConfigSubBaseDlg::eventFilter(watched, event);
}

void CSheetStatusBarIndexSet::refreshList(int marketId)
{
    CustomTableModel* pModel = (CustomTableModel*)ui->sheetStatus_tableView->model();
    if (nullptr == pModel || nullptr == m_pIData) {
        return;
    }
    m_availableIndexItems.clear();
    
    vector<int> arrMarket = {};
    if (marketId == -1){
        arrMarket.push_back(QSE_SHANGHAI);
        arrMarket.push_back(QSE_SHENZHEN);
        arrMarket.push_back(QSE_ETRANSFER);
        arrMarket.push_back(QSE_SK);
        arrMarket.push_back(QSE_ZK);
        arrMarket.push_back(QSE_HONGKONG);
    }else if (marketId == -2 || marketId == -3){
        arrMarket.push_back(QSE_ETRANSFER);
    }else{
        arrMarket.push_back(marketId);
    }

    for (unsigned int k = 0; k < arrMarket.size(); k++){
        if (arrMarket[k] == QSE_ETRANSFER){
            unsigned char Group[2] = { 0 };
            switch (marketId)
            {
            case -1:
                Group[0] = QGG_BZINDEX;
                Group[1] = QSG_INDEX;
                break;
            case -2:
                Group[0] = QGG_BZINDEX;
                break;
            case -3:
                Group[0] = QSG_INDEX;
                break;
            default:
                return;
            }

            int CycleCount = (marketId == -1 ? 2 : 1);
            for (int j = 0; j < CycleCount; j++){
                tagGDCommListDataParam commListCount = { 0 };
                commListCount.Exchange = arrMarket[k];       //市场类别
                commListCount.Group = Group[j];
                if (m_pIData->GetDataCount(MAKEWORD(MGD_COMMODITYLIST, CGD_BYEXCHANGE), (void*)&commListCount) >= 0) {
                    if (commListCount.Count > 0) {
                        tagGDCommListDataParam GDCommListDataParam = { 0 };
                        GDCommListDataParam.Count = commListCount.Count;
                        GDCommListDataParam.pCommodityList = new BLKCOMMPTR[GDCommListDataParam.Count + 1];
                        GDCommListDataParam.Exchange = arrMarket[k];
                        GDCommListDataParam.Group = Group[j];
                        if (nullptr != GDCommListDataParam.pCommodityList && m_pIData->GetData(MAKEWORD(MGD_COMMODITYLIST, CGD_BYEXCHANGE), (void*)&GDCommListDataParam) >= 0) {
                            QVector<TableItem> items = {};
                            for (int i = 0; i < GDCommListDataParam.Count; i++) {
                                //自己过滤
                                if (Group[j] == GDCommListDataParam.pCommodityList[i].Commodity.Group) {
                                    FIELD_PARAM FieldPrarm;
                                    memset(&FieldPrarm, 0, sizeof(FIELD_PARAM));
                                    FieldPrarm.wFieldID = IDF_COMMODITY_NAME;
                                    m_pIData->GetFieldValue(&GDCommListDataParam.pCommodityList[i].Commodity, 1, &FieldPrarm, 1);

                                    TableItem item;
                                    item.stockCode = QString(GDCommListDataParam.pCommodityList[i].Commodity.Code);
                                    item.stockName = QString::fromWCharArray(FieldPrarm.szValue);
                                    item.userData = QVariant::fromValue(GDCommListDataParam.pCommodityList[i].Commodity);
                                    items.append(item);
                                }
                            }
                            m_availableIndexItems.append(items);

                            delete[] GDCommListDataParam.pCommodityList;
                            GDCommListDataParam.pCommodityList = nullptr;
                        }
                    }
                }
            }
        }
        else
        {
            tagGDCommListDataParam commListCount = {0};
            commListCount.Exchange = arrMarket[k];       //市场类别
            commListCount.Group = QSG_INDEX;
            if (m_pIData->GetDataCount(MAKEWORD(MGD_COMMODITYLIST, CGD_BYEXCHANGE), (void*)&commListCount) >= 0) {
                if (commListCount.Count > 0) {
                    tagGDCommListDataParam GDCommListDataParam = { 0 };
                    GDCommListDataParam.Count = commListCount.Count;
                    GDCommListDataParam.pCommodityList = new BLKCOMMPTR[GDCommListDataParam.Count + 1];
                    GDCommListDataParam.Exchange = arrMarket[k];
                    GDCommListDataParam.Group = QSG_INDEX;
                    if (nullptr != GDCommListDataParam.pCommodityList && m_pIData->GetData(MAKEWORD(MGD_COMMODITYLIST, CGD_BYEXCHANGE), (void*)&GDCommListDataParam) >= 0) {
                        QVector<TableItem> items = {};
                        for (int i = 0; i < GDCommListDataParam.Count; i++) {
                            //需要自己过滤指数
                            if (QSG_INDEX == GDCommListDataParam.pCommodityList[i].Commodity.Group) {
                                FIELD_PARAM FieldPrarm;
                                memset(&FieldPrarm, 0, sizeof(FIELD_PARAM));
                                FieldPrarm.wFieldID = IDF_COMMODITY_NAME;
                                m_pIData->GetFieldValue(&GDCommListDataParam.pCommodityList[i].Commodity, 1, &FieldPrarm, 1);

                                TableItem item;
                                item.stockCode = QString(GDCommListDataParam.pCommodityList[i].Commodity.Code);
                                item.stockName = QString::fromWCharArray(FieldPrarm.szValue);
                                item.userData = QVariant::fromValue(GDCommListDataParam.pCommodityList[i].Commodity);
                                items.append(item);
                            }
                        }
                        m_availableIndexItems.append(items);

                        delete[] GDCommListDataParam.pCommodityList;
                        GDCommListDataParam.pCommodityList = nullptr;
                    }
                }
            }
        }
    }

    applyAvailableIndexFilter();
}

// 根据搜索框内容刷新左侧“可选指数”列表。
// m_availableIndexItems 保存完整指数集合，本函数只把 matchesSearchText 命中的项重新填入表格模型。
// 如果过滤前左侧列表正处于选中状态，先清理弹框级选中态，避免过滤后旧行号残留。
void CSheetStatusBarIndexSet::applyAvailableIndexFilter()
{
    CustomTableModel* pModel = static_cast<CustomTableModel*>(ui->sheetStatus_tableView->model());
    if (nullptr == pModel) {
        return;
    }

    if (m_activeTable == ui->sheetStatus_tableView) {
        clearActiveStatusRow();
    }
    clearSelectedAvailableItem();

    pModel->clearData();

    QVector<TableItem> items;
    for (const TableItem& item : m_availableIndexItems) {
        if (matchesSearchText(item)) {
            items.append(item);
        }
    }

    pModel->addData(items);
}

// 判断单个指数是否匹配当前搜索文本。
// 支持指数代码/名称直接包含匹配，也支持中文名称的拼音首字母模糊匹配；
// 匹配时会忽略空格、全角空格和中文括号，便于用户用代码、中文或拼音快速筛选指数。
bool CSheetStatusBarIndexSet::matchesSearchText(const TableItem& item) const
{
    if (m_filterText.isEmpty()) {
        return true;
    }

    if (item.stockCode.contains(m_filterText, Qt::CaseInsensitive)
        || item.stockName.contains(m_filterText, Qt::CaseInsensitive)) {
        return true;
    }

    wchar_t searchBuff[MAX_FIELD_STRVALUE_SIZE] = { L"" };
    wchar_t nameBuff[MAX_FIELD_STRVALUE_SIZE] = { L"" };
    const int maxBufferChars = _countof(searchBuff) - 1;
    QString upperText = m_filterText.toUpper().left(maxBufferChars);
    QString stockName = item.stockName.left(maxBufferChars);
    upperText.toWCharArray(searchBuff);
    stockName.toWCharArray(nameBuff);

    const int searchLen = static_cast<int>(wcslen(searchBuff));
    const int nameLen = static_cast<int>(wcslen(nameBuff));
    if (searchLen <= 0 || nameLen <= 0 || nameLen < searchLen) {
        return false;
    }

    auto matchString = [](const TCHAR* code, int codeLen, const TCHAR* str, int strLen) -> bool {
        if (strLen < codeLen) {
            return false;
        }

        int k = 0;
        int k2 = 0;
        for (; k < codeLen && k2 < strLen; k++, k2++) {
            for (; k < codeLen && (code[k] == L' ' || code[k] == L'　' || code[k] == L'（' || code[k] == L'）'); k++);
            if (k >= codeLen) {
                return false;
            }

            for (; k2 < strLen && (str[k2] == L' ' || str[k2] == L'　' || str[k2] == L'（' || str[k2] == L'）'); k2++);
            if (k2 >= strLen) {
                return false;
            }

            if (code[k] == L'.' || code[k] == L'?') {
                continue;
            }

            if (code[k] == str[k2]) {
                continue;
            }

            if (code[k] >= L'a' && code[k] <= L'z') {
                if (code[k] - L'a' + L'A' == str[k2]) {
                    continue;
                }
            }
            else if (code[k] >= L'A' && code[k] <= L'Z') {
                if (code[k] - L'A' + L'a' == str[k2]) {
                    continue;
                }
            }

            if (CQLMatchCH::MatchPinYin(str[k2], code[k])) {
                continue;
            }

            return false;
        }

        return k == codeLen;
    };

    const int maxOffset = nameLen - searchLen;
    if (matchString(searchBuff, searchLen, nameBuff, nameLen)) {
        return true;
    }

    for (int i = 1; i <= maxOffset; i++) {
        if (matchString(searchBuff, searchLen, nameBuff + i, nameLen - i)) {
            return true;
        }
    }

    return false;
}

// 清洗搜索框输入，只保留数字、英文字母和中文。
// 过滤空格、标点和其他特殊字符，避免无效字符影响指数代码、名称和拼音匹配。
QString CSheetStatusBarIndexSet::sanitizeSearchText(const QString& text) const
{
    QString result;
    result.reserve(text.size());

    for (const QChar& ch : text) {
        ushort unicode = ch.unicode();
        const bool isDigit = (unicode >= '0' && unicode <= '9');
        const bool isLetter = (unicode >= 'a' && unicode <= 'z') || (unicode >= 'A' && unicode <= 'Z');
        const bool isChinese = (unicode >= 0x4E00 && unicode <= 0x9FFF);
        if (isDigit || isLetter || isChinese) {
            result.append(ch);
        }
    }

    return result;
}

// 读取指定栏位的指数配置并填充到指数设置页右侧表格。
// 配置项来自 STATUSVIEW/IndexCol{ID}_Ex_Code_{1-3} 和 IndexCol{ID}_Ex_Name_{1-3}。
// 若该栏没有任何有效配置，说明用户配置缺失或首次安装，自动调用 loadDefaultIndex 加载该栏默认指数。
void CSheetStatusBarIndexSet::loadIndexItems(QTableView* pList, int ID)
{
    if (nullptr == m_pIConfig->pFileConfFuncs) {
        return;
    }

    wchar_t buff[30] = { 0 };

    QVector<TableItem> items = {};
    for (int i = 0; i < MAX_INDEX_COUNT; i++){
        memset(buff, 0, sizeof(buff));
        QString colName("IndexCol%1_Ex_Code_%2");
        QString nameName("IndexCol%1_Ex_Name_%2");

        colName = colName.arg(ID).arg(i + 1);
        nameName = nameName.arg(ID).arg(i + 1);
        m_pIConfig->pFileConfFuncs->GetLongString(L"STATUSVIEW", colName.toStdWString().c_str(), L"", buff, _countof(buff) - 1, nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
        QString strSetting = QString::fromWCharArray(buff);
        wchar_t nameBuff[64] = { 0 };
        m_pIConfig->pFileConfFuncs->GetLongString(L"STATUSVIEW", nameName.toStdWString().c_str(), L"", nameBuff, _countof(nameBuff) - 1, nullptr, CUSTOM_CONFIG_USRCFG_VIEW);
        QString savedName = QString::fromWCharArray(nameBuff);
        if (!strSetting.isEmpty()){
			m_initSetConfig.insert(colName, strSetting);
            m_initSetConfig.insert(nameName, savedName);
            //  [4/11/2016 zk]
            int pos = strSetting.indexOf(".");
            //没有找到或者首位为"."
            if (pos <= 0){
                //QConfigManager::WriteLog((string(__FILE__) + "分隔符错误").c_str());
                continue;
            }
            //读取市场ID和商品ID
            QString strMarket = strSetting.left(pos);
            int marketid = strMarket.toInt();
            if (marketid < 0){
                //QConfigManager::WriteLog((string(__FILE__) + "市场ID错误:" + string(strMarket)).c_str());
                continue;
            }
            QString strCode = strSetting.mid(pos + 1);
            COMREF comm;
            memset(&comm, 0, sizeof(comm));
            comm.Group = QSG_INDEX;
            comm.Exchange = marketid;
            ql_strncpy(comm.Code, strCode.toUtf8().constData(), _countof(comm.Code));

            QString stockName = savedName;
            if (m_pIData && m_pIData->ConvertCommodityFromCodeA(&comm, strCode.toUtf8().constData())){
                FIELD_PARAM FieldPrarm;
                memset(&FieldPrarm, 0, sizeof(FIELD_PARAM));
                FieldPrarm.wFieldID = IDF_COMMODITY_NAME;
                m_pIData->GetFieldValue(&comm, 1, &FieldPrarm, 1);
                QString dataName = QString::fromWCharArray(FieldPrarm.szValue);
                if (!dataName.isEmpty() && dataName != strCode) {
                    stockName = dataName;
                }
            }

            if (stockName.isEmpty() || stockName == strCode) {
                stockName = resolveIndexNameFromCommodityList(m_pIData, comm.Exchange, strCode);
            }
            if (stockName.isEmpty() || stockName == strCode) {
                stockName = knownIndexName(comm.Exchange, strCode);
            }
            if (stockName.isEmpty()) {
                stockName = strCode;
            }

            TableItem item;
            item.stockCode = QString(comm.Code);
            item.stockName = stockName;
            item.userData = QVariant::fromValue(comm);
            items.append(item);
        }
		else
		{
			m_initSetConfig.insert(colName, "");
            m_initSetConfig.insert(nameName, "");
		}
    }
    ((CustomTableModel*)pList->model())->addData(items);
    resetRightTableScroll(pList);

    if (((CustomTableModel*)pList->model())->rowCount() <= 0){
        loadDefaultIndex(pList, ID);
    }
}

// 为指定栏位加载默认指数。
// 默认映射固定为：1=上证指数000001，2=深证成指399001，3=创业板指399006，4=北证50 899050。
// 该逻辑用于首次安装、用户配置为空以及恢复默认场景，保证底部指数栏始终有四个基础指数。
bool CSheetStatusBarIndexSet::loadDefaultIndex(QTableView* pList, int ID)
{
    unsigned char exchangeid;
    QString strCode("");

    switch (ID) {
    case 1:
        exchangeid = QSE_SHANGHAI;
        strCode = "000001";
        break;
    case 2:
        exchangeid = QSE_SHENZHEN;
        strCode = "399001";
        break;
    case 3:
        exchangeid = QSE_SHENZHEN;
        strCode = "399006";
        break;
    case 4:
        exchangeid = QSE_GZ;
        strCode = "899050";
        break;
    default:
        return false;
    }

    QString fallbackName = knownIndexName(exchangeid, strCode);
    setTableDefaultIndex(pList, exchangeid, strCode, fallbackName);
    return true;
}

// 将单个表格重置为一个默认指数项。
// 用于恢复默认和无配置兜底，只负责更新界面模型，不直接写配置文件。
void CSheetStatusBarIndexSet::setTableDefaultIndex(QTableView* pList, unsigned char exchange, const QString& code, const QString& fallbackName)
{
    if (nullptr == pList || nullptr == pList->model()) {
        return;
    }

    CustomTableModel* model = static_cast<CustomTableModel*>(pList->model());
    model->clearData();

    COMREF comm;
    memset(&comm, 0, sizeof(comm));
    comm.Group = QSG_INDEX;
    comm.Exchange = exchange;
    ql_strncpy(comm.Code, code.toUtf8().constData(), _countof(comm.Code));

    QString stockName = fallbackName;
    if (m_pIData && m_pIData->ConvertCommodityFromCodeA(&comm, code.toUtf8().constData())) {
        FIELD_PARAM fieldParam;
        memset(&fieldParam, 0, sizeof(FIELD_PARAM));
        fieldParam.wFieldID = IDF_COMMODITY_NAME;
        m_pIData->GetFieldValue(&comm, 1, &fieldParam, 1);
        QString dataName = QString::fromWCharArray(fieldParam.szValue);
        if (!dataName.isEmpty() && dataName != code) {
            stockName = dataName;
        }
    }
    if (stockName.isEmpty() || stockName == code) {
        stockName = resolveIndexNameFromCommodityList(m_pIData, exchange, code);
    }
    if (stockName.isEmpty() || stockName == code) {
        stockName = knownIndexName(exchange, code);
    }
    if (stockName.isEmpty()) {
        stockName = code;
    }

    TableItem item;
    item.stockCode = QString(comm.Code);
    item.stockName = stockName;
    item.userData = QVariant::fromValue(comm);
    model->addData(item);
    resetRightTableScroll(pList);
}

QTableView* CSheetStatusBarIndexSet::rightTableForButton(QPushButton* pButton) const
{
    if (pButton == ui->sheetStatus_pushButton_1) {
        return ui->sheetStatus_tableView_1;
    }
    if (pButton == ui->sheetStatus_pushButton_2) {
        return ui->sheetStatus_tableView_2;
    }
    if (pButton == ui->sheetStatus_pushButton_3) {
        return ui->sheetStatus_tableView_3;
    }
    if (pButton == ui->sheetStatus_pushButton_4) {
        return ui->sheetStatus_tableView_4;
    }

    return nullptr;
}

// 初始化 5 个状态表和右侧 4 个可操作表，统一建立弹框级选中上下文。
void CSheetStatusBarIndexSet::initStatusTableInteraction()
{
    m_statusTables.clear();
    m_statusTables
        << ui->sheetStatus_tableView
        << ui->sheetStatus_tableView_1
        << ui->sheetStatus_tableView_2
        << ui->sheetStatus_tableView_3
        << ui->sheetStatus_tableView_4;

    m_rightTables.clear();
    m_rightTables
        << ui->sheetStatus_tableView_1
        << ui->sheetStatus_tableView_2
        << ui->sheetStatus_tableView_3
        << ui->sheetStatus_tableView_4;

    for (QTableView* tableView : m_statusTables) {
        registerStatusTable(tableView);
    }
    for (QTableView* tableView : m_rightTables) {
        initOperationButtonsForTable(tableView);
    }

    clearActiveStatusRow();
}

// 注册参与唯一选中态的表，点击和 selectionModel 变化都统一收口到 setActiveStatusRow。
void CSheetStatusBarIndexSet::registerStatusTable(QTableView* pTableView)
{
    if (nullptr == pTableView || nullptr == pTableView->viewport() || nullptr == pTableView->selectionModel()) {
        return;
    }

    pTableView->viewport()->installEventFilter(this);
    pTableView->viewport()->setMouseTracking(true);

    connect(pTableView, &QTableView::clicked, this, [this, pTableView](const QModelIndex& index) {
        if (!index.isValid()) {
            return;
        }
        if (pTableView == ui->sheetStatus_tableView) {
            updateSelectedAvailableItem(index.row());
        }
        setActiveStatusRow(pTableView, index.row());
    });

    connect(pTableView->selectionModel(), &QItemSelectionModel::selectionChanged,
        this, [this, pTableView](const QItemSelection& selected, const QItemSelection&) {
            handleStatusTableSelectionChanged(pTableView, selected);
        });
}

// 为右侧已添加指数表创建上移、下移、删除按钮。
void CSheetStatusBarIndexSet::initOperationButtonsForTable(QTableView* pTableView)
{
    if (nullptr == pTableView || nullptr == pTableView->viewport() || m_operationButtons.contains(pTableView)) {
        return;
    }

    const StatusIndexOperationButtonSpec upSpec = {
        OperationMoveUp,
        ":/Res/Skin/Res/shangyi-moren.svg",
        ":/Res/Skin/Res/shangyi-gaoliang.svg",
        ":/Res/Skin/Res/shangyi-zhihui.svg",
        ":/Res/Skin/Res/shangyi-xianshi.svg",
        QSize(65, 26)
    };
    const StatusIndexOperationButtonSpec downSpec = {
        OperationMoveDown,
        ":/Res/Skin/Res/xiayi-moren.svg",
        ":/Res/Skin/Res/xiayi-gaoliang.svg",
        ":/Res/Skin/Res/xiayi-zhihui.svg",
        ":/Res/Skin/Res/xiayi-xianshi.svg",
        QSize(65, 26)
    };
    const StatusIndexOperationButtonSpec removeSpec = {
        OperationRemove,
        ":/Res/Skin/Res/shanchu-moren.svg",
        ":/Res/Skin/Res/shanchu-gaoliang.svg",
        QString(),
        ":/Res/Skin/Res/shanchu-xianshi.svg",
        QSize(36, 26)
    };

    OperationButtons buttons;
    buttons.up = new StatusIndexOperationButton(upSpec, pTableView->viewport());
    buttons.down = new StatusIndexOperationButton(downSpec, pTableView->viewport());
    buttons.remove = new StatusIndexOperationButton(removeSpec, pTableView->viewport());
    buttons.up->setMouseTracking(true);
    buttons.down->setMouseTracking(true);
    buttons.remove->setMouseTracking(true);

    buttons.up->installEventFilter(this);
    buttons.down->installEventFilter(this);
    buttons.remove->installEventFilter(this);

    connect(buttons.up, &QPushButton::clicked, this, [this]() {
        handleOperationButtonClicked(OperationMoveUp);
    });
    connect(buttons.down, &QPushButton::clicked, this, [this]() {
        handleOperationButtonClicked(OperationMoveDown);
    });
    connect(buttons.remove, &QPushButton::clicked, this, [this]() {
        handleOperationButtonClicked(OperationRemove);
    });

    auto syncOperationButtonsOnScroll = [this, pTableView]() {
        hideOperationTip();
        if (pTableView == m_operationTable) {
            updateOperationButtons(pTableView);
        }
    };
    if (pTableView->verticalScrollBar()) {
        connect(pTableView->verticalScrollBar(), &QScrollBar::valueChanged, this, syncOperationButtonsOnScroll);
    }
    if (pTableView->horizontalScrollBar()) {
        connect(pTableView->horizontalScrollBar(), &QScrollBar::valueChanged, this, syncOperationButtonsOnScroll);
    }

    m_operationButtons.insert(pTableView, buttons);
    hideOperationButtons(pTableView);
}

// 根据鼠标位置切换右侧行操作按钮目标，hover 不触发选中变化。
void CSheetStatusBarIndexSet::updateOperationButtonsForMouse(QTableView* pTableView, const QPoint& pos)
{
    if (!isRightTable(pTableView) || nullptr == pTableView->model()) {
        restoreOperationButtonsToActiveRow();
        return;
    }

    const QModelIndex hoverIndex = pTableView->indexAt(pos);
    if (!hoverIndex.isValid()) {
        restoreOperationButtonsToActiveRow();
        return;
    }

    setOperationButtonTarget(pTableView, hoverIndex.row());
}

// 设置右侧行操作按钮显示目标，目标可以来自选中行，也可以来自 hover 行。
void CSheetStatusBarIndexSet::setOperationButtonTarget(QTableView* pTableView, int row)
{
    if (!isRightTable(pTableView) || nullptr == pTableView->model()
        || row < 0 || row >= pTableView->model()->rowCount()) {
        clearOperationButtonTarget();
        return;
    }

    if (m_operationTable != pTableView || m_operationRow != row) {
        hideOperationTip();
        for (QTableView* tableView : m_rightTables) {
            hideOperationButtons(tableView);
        }
        m_operationTable = pTableView;
        m_operationRow = row;
    }

    updateOperationButtons(pTableView, pTableView->model()->index(row, 0));
}

// 清空右侧行操作按钮显示目标。
void CSheetStatusBarIndexSet::clearOperationButtonTarget()
{
    hideOperationTip();
    for (QTableView* tableView : m_rightTables) {
        hideOperationButtons(tableView);
    }
    m_operationTable = nullptr;
    m_operationRow = -1;
}

// 鼠标离开 hover 行后，优先恢复到当前右侧选中行；没有右侧选中行则隐藏。
void CSheetStatusBarIndexSet::restoreOperationButtonsToActiveRow()
{
    if (isRightTable(m_activeTable) && nullptr != m_activeTable->model()
        && m_activeRow >= 0 && m_activeRow < m_activeTable->model()->rowCount()) {
        setOperationButtonTarget(m_activeTable, m_activeRow);
        return;
    }

    clearOperationButtonTarget();
}

// 根据当前操作目标行定位操作按钮，按钮目标由 m_operationTable/m_operationRow 统一保存。
void CSheetStatusBarIndexSet::updateOperationButtons(QTableView* pTableView, const QModelIndex& index)
{
    if (nullptr == pTableView || nullptr == pTableView->model() || nullptr == pTableView->viewport() || !m_operationButtons.contains(pTableView)) {
        return;
    }

    if (pTableView != m_operationTable || m_operationRow < 0 || !isRightTable(pTableView)) {
        hideOperationButtons(pTableView);
        return;
    }

    QModelIndex targetIndex = index;
    if (!targetIndex.isValid()) {
        targetIndex = pTableView->model()->index(m_operationRow, 0);
    }

    if (!targetIndex.isValid() || targetIndex.model() != pTableView->model() || targetIndex.row() != m_operationRow
        || targetIndex.row() < 0 || targetIndex.row() >= pTableView->model()->rowCount()) {
        hideOperationButtons(pTableView);
        return;
    }

    QRect rowRect = pTableView->visualRect(targetIndex.sibling(targetIndex.row(), 0));
    if (!rowRect.isValid() || rowRect.bottom() < 0 || rowRect.top() >= pTableView->viewport()->height()) {
        hideOperationButtons(pTableView);
        return;
    }

    OperationButtons& buttons = m_operationButtons[pTableView];
    auto setOperationButtonEnabled = [](QPushButton* button, bool enabled) {
        StatusIndexOperationButton* operationButton = dynamic_cast<StatusIndexOperationButton*>(button);
        if (operationButton) {
            operationButton->setOperationEnabled(enabled);
        } else if (button) {
            button->setEnabled(enabled);
        }
    };
    const int rowCount = pTableView->model()->rowCount();
    setOperationButtonEnabled(buttons.up, targetIndex.row() > 0);
    setOperationButtonEnabled(buttons.down, targetIndex.row() < rowCount - 1);
    setOperationButtonEnabled(buttons.remove, true);

    QPushButton* buttonList[] = { buttons.up, buttons.down, buttons.remove };
    const int buttonCount = 3;
    const int totalWidth = buttonCount * kOperationButtonSize + (buttonCount - 1) * kOperationButtonSpacing;
    int x = rowRect.right() - kOperationButtonRightMargin - totalWidth + 1;
    const int minX = rowRect.left() + 2;
    if (x < minX) {
        x = minX;
    }
    const int y = rowRect.top() + (rowRect.height() - kOperationButtonSize) / 2;
    if (x + totalWidth > rowRect.right() + 1 || y < rowRect.top() || y + kOperationButtonSize > rowRect.bottom() + 1) {
        hideOperationButtons(pTableView);
        return;
    }

    for (QPushButton* button : buttonList) {
        if (nullptr == button) {
            continue;
        }
        button->setGeometry(x, y, kOperationButtonSize, kOperationButtonSize);
        button->show();
        button->raise();
        x += kOperationButtonSize + kOperationButtonSpacing;
    }
}

// 延迟创建操作按钮提示图，所有按钮共用一个浮层，避免每个按钮重复维护提示控件。
void CSheetStatusBarIndexSet::ensureOperationTipLabel()
{
    if (m_operationTipLabel) {
        return;
    }

    m_operationTipLabel = new QLabel(this);
    m_operationTipLabel->setObjectName("sheetStatusOperationTip");
    m_operationTipLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_operationTipLabel->setScaledContents(true);
    m_operationTipLabel->hide();
}

// 鼠标悬浮到可用操作按钮时显示对应提示图，提示图贴着当前操作行下边框。
void CSheetStatusBarIndexSet::showOperationTip(QPushButton* button)
{
    StatusIndexOperationButton* operationButton = dynamic_cast<StatusIndexOperationButton*>(button);
    if (nullptr == operationButton || !operationButton->isOperationEnabled()
        || operationButton->tipIconPath().isEmpty() || !operationButton->isVisible()
        || nullptr == m_operationTable || nullptr == m_operationTable->viewport()) {
        hideOperationTip();
        return;
    }

    const QRect rowRect = operationTargetRowRect(m_operationTable);
    if (!rowRect.isValid()) {
        hideOperationTip();
        return;
    }

    const QSize tipSize = operationButton->tipSize();
    const QPixmap tipPixmap(operationButton->tipIconPath());
    if (tipSize.isEmpty() || tipPixmap.isNull()) {
        hideOperationTip();
        return;
    }

    ensureOperationTipLabel();
    m_operationTipLabel->setPixmap(tipPixmap);
    m_operationTipLabel->setFixedSize(tipSize);

    const QPoint buttonCenter = button->mapTo(this, QPoint(button->width() / 2, button->height() / 2));
    const QPoint rowBottomLeft = m_operationTable->viewport()->mapTo(this, QPoint(rowRect.left(), rowRect.bottom() + 1));
    const QPoint rowBottomRight = m_operationTable->viewport()->mapTo(this, QPoint(rowRect.right() + 1, rowRect.bottom() + 1));
    int x = buttonCenter.x() - tipSize.width() / 2;
    x = qMax(rowBottomLeft.x(), qMin(x, rowBottomRight.x() - tipSize.width()));
    int y = rowBottomLeft.y();
    if (y + tipSize.height() > height()) {
        y = rowBottomLeft.y() - tipSize.height();
    }

    m_operationTipLabel->move(x, y);
    m_operationTipLabel->show();
    m_operationTipLabel->raise();
}

// 隐藏操作按钮提示图，切换行、滚动、离开表格和点击操作时统一调用。
void CSheetStatusBarIndexSet::hideOperationTip()
{
    if (m_operationTipLabel) {
        m_operationTipLabel->hide();
    }
}

// 获取当前操作按钮目标行在 viewport 内的可视矩形。
QRect CSheetStatusBarIndexSet::operationTargetRowRect(QTableView* pTableView) const
{
    if (nullptr == pTableView || nullptr == pTableView->model()
        || pTableView != m_operationTable || m_operationRow < 0
        || m_operationRow >= pTableView->model()->rowCount()) {
        return QRect();
    }

    const QModelIndex index = pTableView->model()->index(m_operationRow, 0);
    if (!index.isValid()) {
        return QRect();
    }

    QRect rowRect = pTableView->visualRect(index.sibling(index.row(), 0));
    if (!rowRect.isValid() || rowRect.bottom() < 0 || rowRect.top() >= pTableView->viewport()->height()) {
        return QRect();
    }
    return rowRect;
}

// 隐藏指定右侧表上的行操作按钮。
void CSheetStatusBarIndexSet::hideOperationButtons(QTableView* pTableView)
{
    hideOperationTip();
    if (!m_operationButtons.contains(pTableView)) {
        return;
    }

    OperationButtons& buttons = m_operationButtons[pTableView];
    if (buttons.up) {
        buttons.up->hide();
    }
    if (buttons.down) {
        buttons.down->hide();
    }
    if (buttons.remove) {
        buttons.remove->hide();
    }
}

// 隐藏所有右侧表上的行操作按钮。
void CSheetStatusBarIndexSet::hideAllOperationButtons()
{
    for (QTableView* tableView : m_rightTables) {
        hideOperationButtons(tableView);
    }
}

// 判断鼠标是否停留在指定表的操作按钮上，避免从 viewport 进入按钮时误隐藏。
bool CSheetStatusBarIndexSet::isCursorOverOperationButtons(QTableView* pTableView) const
{
    if (!m_operationButtons.contains(pTableView)) {
        return false;
    }

    const OperationButtons& buttons = m_operationButtons[pTableView];
    const QPoint globalPos = QCursor::pos();
    auto containsCursor = [&globalPos](QPushButton* button) {
        return nullptr != button
            && button->isVisible()
            && button->rect().contains(button->mapFromGlobal(globalPos));
    };

    return containsCursor(buttons.up) || containsCursor(buttons.down) || containsCursor(buttons.remove);
}

// 上移、下移、删除操作当前按钮目标行，执行前先同步为唯一选中行。
void CSheetStatusBarIndexSet::handleOperationButtonClicked(int operation)
{
    hideOperationTip();

    QTableView* pTableView = m_operationTable;
    int row = m_operationRow;
    if (nullptr == pTableView || nullptr == pTableView->model() || !m_operationButtons.contains(pTableView)) {
        return;
    }

    if (row < 0 || row >= pTableView->model()->rowCount()) {
        return;
    }

    setActiveStatusRow(pTableView, row);
    row = m_activeRow;

    CustomTableModel* model = static_cast<CustomTableModel*>(pTableView->model());
    QModelIndex index = model->index(row, 0);
    if (!index.isValid()) {
        return;
    }

    switch (operation) {
    case OperationMoveUp:
        if (row > 0) {
            model->moveRow(index, 0);
            resetRightTableScroll(pTableView);
            setActiveStatusRow(pTableView, row - 1);
        }
        break;
    case OperationMoveDown:
        if (row < model->rowCount() - 1) {
            model->moveRow(index, 1);
            resetRightTableScroll(pTableView);
            setActiveStatusRow(pTableView, row + 1);
        }
        break;
    case OperationRemove:
        model->removeData(index);
        resetRightTableScroll(pTableView);
        if (model->rowCount() > 0) {
            setActiveStatusRow(pTableView, qMin(row, model->rowCount() - 1));
        } else {
            clearActiveStatusRow();
            return;
        }
        break;
    default:
        return;
    }

    restoreOperationButtonsToActiveRow();
}

// 右侧单栏达到上限时，在添加按钮上方展示临时提示。
void CSheetStatusBarIndexSet::showMaxIndexCountTip(QWidget* anchor) const
{
    if (nullptr == anchor) {
        return;
    }

    QLabel* tip = new QLabel("每栏最多支持添加3个指数", nullptr,
        Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    tip->setObjectName("StatusIndexMaxCountTip");
    tip->setAttribute(Qt::WA_DeleteOnClose);
    tip->setAttribute(Qt::WA_StyledBackground);
    tip->setAlignment(Qt::AlignCenter);
    repolishWidget(tip);
    tip->adjustSize();

    const QPoint globalPos = anchor->mapToGlobal(QPoint((anchor->width() - tip->width()) / 2, -tip->height() - 6));
    tip->move(globalPos);
    tip->show();

    QTimer::singleShot(3000, tip, &QLabel::close);
}

// 设置 5 个表范围内的唯一选中行，所有选中变化必须经过这个入口。
void CSheetStatusBarIndexSet::setActiveStatusRow(QTableView* pTableView, int row)
{
    if (!isStatusTable(pTableView) || nullptr == pTableView->model() || row < 0 || row >= pTableView->model()->rowCount()) {
        return;
    }

    if (m_syncingSelection) {
        return;
    }

    QScopedValueRollback<bool> syncingRollback(m_syncingSelection, true);
    m_activeTable = pTableView;
    m_activeRow = row;
    clearOperationButtonTarget();
    if (pTableView == ui->sheetStatus_tableView) {
        updateSelectedAvailableItem(row);
    }

    for (QTableView* tableView : m_statusTables) {
        if (tableView == pTableView) {
            continue;
        }
        clearStatusTableSelection(tableView);
    }

    QModelIndex index = pTableView->model()->index(row, 0);
    if (pTableView->selectionModel()) {
        pTableView->selectionModel()->clear();
    }
    pTableView->setCurrentIndex(index);
    pTableView->selectRow(row);
    pTableView->setFocus();
    if (pTableView->viewport()) {
        pTableView->viewport()->update();
    }

    if (isRightTable(pTableView)) {
        setOperationButtonTarget(pTableView, row);
    }
}

// selectionModel 发生变化时兜底同步，防止键盘或 Qt 内部选中绕过点击入口。
void CSheetStatusBarIndexSet::handleStatusTableSelectionChanged(QTableView* pTableView, const QItemSelection& selected)
{
    if (m_syncingSelection || nullptr == pTableView || selected.indexes().isEmpty()) {
        return;
    }

    QModelIndex index = pTableView->currentIndex();
    if (!index.isValid()) {
        index = selected.indexes().constFirst();
    }

    if (index.isValid()) {
        setActiveStatusRow(pTableView, index.row());
    }
}

// 清理弹框内全部表的选中态和操作按钮。
void CSheetStatusBarIndexSet::clearActiveStatusRow()
{
    QScopedValueRollback<bool> syncingRollback(m_syncingSelection, true);
    for (QTableView* tableView : m_statusTables) {
        clearStatusTableSelection(tableView);
    }
    clearOperationButtonTarget();
    m_activeTable = nullptr;
    m_activeRow = -1;
    clearSelectedAvailableItem();
}

// 清理单个表的 Qt 选中态、当前索引和焦点。
void CSheetStatusBarIndexSet::clearStatusTableSelection(QTableView* pTableView) const
{
    if (nullptr == pTableView) {
        return;
    }

    if (pTableView->selectionModel()) {
        pTableView->selectionModel()->clear();
    }
    pTableView->clearSelection();
    pTableView->setCurrentIndex(QModelIndex());
    pTableView->clearFocus();
    if (pTableView->viewport()) {
        pTableView->viewport()->update();
    }
}

// 将左侧可选指数的选中项保存为业务状态，添加按钮不再依赖 QTableView 的临时 currentIndex。
void CSheetStatusBarIndexSet::updateSelectedAvailableItem(int row)
{
    CustomTableModel* model = static_cast<CustomTableModel*>(ui->sheetStatus_tableView->model());
    if (nullptr == model) {
        clearSelectedAvailableItem();
        return;
    }

    m_selectedAvailableItem = model->getItem(row);
    m_hasSelectedAvailableItem = !m_selectedAvailableItem.stockCode.isEmpty();
}

void CSheetStatusBarIndexSet::clearSelectedAvailableItem()
{
    m_selectedAvailableItem = TableItem();
    m_hasSelectedAvailableItem = false;
}

// 添加按钮取左侧指数时，优先使用缓存业务项，再兜底读取当前 Qt 选中态。
TableItem CSheetStatusBarIndexSet::currentAvailableItemForAdd()
{
    if (m_hasSelectedAvailableItem && !m_selectedAvailableItem.stockCode.isEmpty()) {
        return m_selectedAvailableItem;
    }

    CustomTableModel* model = static_cast<CustomTableModel*>(ui->sheetStatus_tableView->model());
    if (nullptr == model) {
        return TableItem();
    }

    QModelIndex index;
    if (m_activeTable == ui->sheetStatus_tableView && m_activeRow >= 0) {
        index = model->index(m_activeRow, 0);
    }
    if (!index.isValid()) {
        index = ui->sheetStatus_tableView->currentIndex();
    }
    if (!index.isValid() && ui->sheetStatus_tableView->selectionModel()) {
        const QModelIndexList selectedRows = ui->sheetStatus_tableView->selectionModel()->selectedRows();
        if (!selectedRows.isEmpty()) {
            index = selectedRows.constFirst();
        }
    }

    TableItem item = model->getItem(index);
    if (!item.stockCode.isEmpty()) {
        m_selectedAvailableItem = item;
        m_hasSelectedAvailableItem = true;
    }
    return item;
}

// 右侧表格隐藏滚动条后，仍要清掉内部滚动偏移，避免数据被滚出视口但用户看不到滚动条。
void CSheetStatusBarIndexSet::resetRightTableScroll(QTableView* pTableView) const
{
    const bool rightTable = pTableView == ui->sheetStatus_tableView_1
        || pTableView == ui->sheetStatus_tableView_2
        || pTableView == ui->sheetStatus_tableView_3
        || pTableView == ui->sheetStatus_tableView_4
        || isRightTable(pTableView);
    if (!rightTable) {
        return;
    }

    if (pTableView->verticalScrollBar()) {
        pTableView->verticalScrollBar()->setValue(0);
    }
    if (pTableView->horizontalScrollBar()) {
        pTableView->horizontalScrollBar()->setValue(0);
    }
    pTableView->scrollToTop();
    if (pTableView->viewport()) {
        pTableView->viewport()->update();
    }
}

// 判断表是否属于右侧已添加指数表。
bool CSheetStatusBarIndexSet::isRightTable(QTableView* pTableView) const
{
    return m_rightTables.contains(pTableView);
}

// 判断表是否参与弹框级唯一选中态。
bool CSheetStatusBarIndexSet::isStatusTable(QTableView* pTableView) const
{
    return m_statusTables.contains(pTableView);
}

void CSheetStatusBarIndexSet::slotComboBoxCurrentIndexChanged(int index)
{
    if (index == -1)
        return;

    m_currentMarketId = ui->sheetStatus_comboBox->itemData(index).toInt();
    m_filterText.clear();
    refreshList(m_currentMarketId);
}

void CSheetStatusBarIndexSet::slotComboBoxEditTextChanged(const QString& text)
{
    QString filterText = sanitizeSearchText(text);
    if (filterText != text) {
        QSignalBlocker blocker(ui->sheetStatus_comboBox->lineEdit());
        ui->sheetStatus_comboBox->lineEdit()->setText(filterText);
    }

    if (ui->sheetStatus_comboBox->currentIndex() >= 0) {
        QSignalBlocker comboBlocker(ui->sheetStatus_comboBox);
        QSignalBlocker editBlocker(ui->sheetStatus_comboBox->lineEdit());
        ui->sheetStatus_comboBox->setCurrentIndex(-1);
        ui->sheetStatus_comboBox->lineEdit()->setText(filterText);
    }

    m_filterText = filterText;
    applyAvailableIndexFilter();
}

void CSheetStatusBarIndexSet::slotBtnClicked()
{
    QPushButton* pBtn = qobject_cast<QPushButton*>(sender());
    QTableView* pTableView = rightTableForButton(pBtn);
    if (nullptr == pBtn || nullptr == pTableView || nullptr == pTableView->model()) {
        return;
    }

    CustomTableModel* pModelRight = static_cast<CustomTableModel*>(pTableView->model());

    if (pModelRight->rowCount() >= MAX_INDEX_COUNT) {
        showMaxIndexCountTip(pBtn);
        return;
    }

    const TableItem item = currentAvailableItemForAdd();
    if (item.stockCode.isEmpty()) {
        return;
    }

    if (pModelRight->addData(item)) {
        resetRightTableScroll(pTableView);
        setActiveStatusRow(pTableView, pModelRight->rowCount() - 1);
    }
}

bool CSheetStatusBarIndexSet::checkDataValid()
{
	bool ret = true;

	int AlternateTime= ui->sheetStatus_lineEdit->text().toInt();
	if (AlternateTime < 3 || AlternateTime > 300)
	{
		QMessageBox::information(this, tr("提示"), tr("指数滚动间隔时间设置非法！"));
		ret = false;
	}
	
	return ret;
}
