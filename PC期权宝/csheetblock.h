#ifndef CSHEETBLOCK_H
#define CSHEETBLOCK_H

#include <QAbstractTableModel>
#include <QStyledItemDelegate>
#include <QPainterPath>

#include "QBaseDlg.h"
#include "MarketGlobal.h"

//系统自选股 界面

namespace Ui {
    class CSheetBlock;
}

enum fileType
{
	enFileType_invalid = 0,		// 无效格式
	enFileType_qlb = 1,			// qlb格式
	enFileType_txt = 2,			// txt格式
	enFileType_TDX_EBK = 3,		// 通达信自选股格式
};

enum getExhangeProperty
{
	enGetExchangeID = 1,		// 根据name取id
	enGetExchangeName = 2,		// 根据id取name
};

typedef struct tagqlbsaveStockCode
{
	unsigned char Exchange;
    char StockCode[7];	// 证券代码
} QLBSAVE_STOCKCODE;

typedef struct _TableItem {
    QString stockCode;
    QString stockName;
    QVariant userData;
}TableItem;

class CustomTableModel : public QAbstractTableModel 
{
    Q_OBJECT
public:
    CustomTableModel(QObject* parent = nullptr) : QAbstractTableModel(parent) {}

    // 存储所有数据（大数据量时建议分页或动态加载）
    QVector<TableItem> dataList = {};

    int rowCount(const QModelIndex& parent = QModelIndex()) const override {
        (void)parent;
        return dataList.size();
    }

    int columnCount(const QModelIndex& parent = QModelIndex()) const override {
        (void)parent;
        return 1;
    }

    QVariant data(const QModelIndex& index, int role) const override {
        if (!index.isValid()) return QVariant();

        const TableItem& item = dataList[index.row()];

        switch (role) {
        case Qt::DisplayRole:
            if (index.column() == 0)
                return QString("%1     %2").arg(item.stockCode).arg(item.stockName);
            break;
        // case Qt::TextAlignmentRole:
        //     if (index.column() == 0)
        //         return Qt::AlignLeft | Qt::AlignVCenter;
        //     else if (index.column() == 1)
        //         return Qt::AlignLeft | Qt::AlignVCenter;
        //     break;
        }
        return QVariant();
    }

    // 添加数据（批量操作）
    void addData(const QVector<TableItem>& items) {

        if (items.isEmpty()) {
            return;
        }

        beginInsertRows(QModelIndex(), dataList.size(), dataList.size() + items.size() - 1);
        dataList.append(items);
        endInsertRows();
    }

    bool addData(const TableItem& item) {

        if (item.stockCode.isEmpty()) {
            return false;
        }

        bool bFind = find_if(dataList.begin(), dataList.end(), [&item](const TableItem& data) -> bool {
            return data.stockCode == item.stockCode;
        }) != dataList.end();

        if (bFind) {
            return false;
        }

        const int insertRow = dataList.size();
        beginInsertRows(QModelIndex(), insertRow, insertRow);
        dataList.append(item);
        endInsertRows();
        return true;
    }

    void removeData(const QModelIndex& currentIndex) {
        if (currentIndex.isValid() && currentIndex.row() < dataList.size()) {
            beginRemoveRows(QModelIndex(), currentIndex.row(), currentIndex.row());
            dataList.remove(currentIndex.row());
            endRemoveRows();
        }
    }

    //清空数据
    void clearData() {
        if (dataList.isEmpty())
            return;

        beginRemoveRows(QModelIndex(), 0, dataList.size() - 1);
        dataList.clear();
        endRemoveRows();
    }

    // 移动行 direction 0:向上,1:向下
    void moveRow(const QModelIndex& curIndex,int direction){
        int from = curIndex.row();
        int to = 0 == direction ? from - 1 : from + 1;
        if (from < 0 || to < 0 || from >= dataList.size() || to >= dataList.size() || from == to)
            return;

        beginRemoveRows(QModelIndex(), from, from);
        auto row = dataList.takeAt(from);
        endRemoveRows();

        beginInsertRows(QModelIndex(), to, to);
        dataList.insert(to, row);
        endInsertRows();
    }

    //获取指定行数据
    TableItem getItem(int row) const {
        if (row >= 0 && row < dataList.size()) {
            return dataList.at(row);
        }
        return TableItem(); // 返回空对象（各成员为默认值）
    }

    TableItem getItem(const QModelIndex& currentIndex) const {
        if (currentIndex.isValid() && currentIndex.row() < dataList.size()) {
            return dataList.at(currentIndex.row());
        }
        return TableItem();
    }

	// 取所有数据
	QVector<TableItem> getAllData() const {
		return dataList; // 假设数据存储在m_dataList成员中
	}
};

class CSheetBlock : public CSysConfigSubBaseDlg
{
    Q_OBJECT
public:
    CSheetBlock(QWidget* pParent = nullptr);
    virtual ~CSheetBlock();

public slots:
    void slotSave() override;
    void slotComboBox1CurrentIndexChanged(int index);//股票类型切换
    void slotComboBox2CurrentIndexChanged(int index);//自选股类型切换
    void slotBtnClicked();                          //按钮点击统一槽
    void slotTextChanged(const QString& text);

protected:
    bool MatchString(const TCHAR* code, int codelen, const TCHAR* str, int strlen);
    bool MatchAllString(const TCHAR* code, int codelen, const TCHAR* str, int strlen);

private:
    Ui::CSheetBlock* ui;

    //自选股个数和板块商品结构列表指针
    typedef struct _tagUserBlockItem {
        size_t stStockCount;  //股票数,对应pBlkStk列表数量
        BLOCK bkData;
        BLKSTKPTR* pBlkStk;

        _tagUserBlockItem() {
            stStockCount = 0;
            pBlkStk = nullptr;
            memset(&bkData, 0, sizeof(bkData));
        }

		_tagUserBlockItem(const _tagUserBlockItem& other) {
			stStockCount = other.stStockCount;
			memcpy((void *)(&bkData), (void *)(&(other.bkData)), sizeof(BLOCK));
			pBlkStk = nullptr;
			//
			if (stStockCount > 0)
			{
				pBlkStk = new BLKSTKPTR[stStockCount];
				memset((void *)(pBlkStk), 0, stStockCount * sizeof(BLKSTKPTR));
				memcpy(pBlkStk, other.pBlkStk, stStockCount * sizeof(BLKSTKPTR));
			}
		}

		void operator=(const _tagUserBlockItem& other)
		{
			stStockCount = other.stStockCount;
			memcpy((void *)(&bkData), (void *)(&(other.bkData)), sizeof(BLOCK));
			pBlkStk = nullptr;
			//
			if (stStockCount > 0)
			{
				pBlkStk = new BLKSTKPTR[stStockCount];
				memset((void *)(pBlkStk), 0, stStockCount * sizeof(BLKSTKPTR));
				memcpy(pBlkStk, other.pBlkStk, stStockCount * sizeof(BLKSTKPTR));
			}
		}

		bool operator==(const _tagUserBlockItem& other) const
		{
			if (memcmp(&bkData, &(other.bkData), sizeof(bkData)) != 0)	// 板块信息不一样
				return false;
			if (stStockCount != other.stStockCount)	// 自选股数据不一样
				return false;
			
			if (stStockCount != 0 && other.stStockCount != 0	// 都有自选股
				&& pBlkStk && other.pBlkStk)
			{
				for (unsigned int i = 0; i < stStockCount && i < other.stStockCount; i++)
				{
					if (memcmp(&pBlkStk[i], &(other.pBlkStk[i]), sizeof(BLKSTKPTR)) != 0)
						return false;
				}
			}

			return true;
		}

		bool operator!=(const _tagUserBlockItem& other) const
		{
			return !(*this == other);
		}
    }UserBlockItem;

    void loadConfig() override;
    void addRootBlock(int nType);
	unsigned int addSubBlock(tagGDBlockListData &GDBlockListData, QVector<BLOCK> &aryTemp);
    void refreshStockList(int groudid);
    void refreshBlockList(int blockid);
    void refreshCurBlock();

    QVector<BLOCK> m_aryBlock{};		// 板块
    int m_oldBlockGroupId{-1};
    QVector<UserBlockItem> m_vtrUserBlock{};
	QVector<UserBlockItem> m_vtrUserBlock_Init{};
    QVector<TableItem> m_tableItemVtr{};	
public:
	void exportUserBlockToFile(QString userBlockName, QVariant userBlockID);
	void importUserBlockFromFile(QString userBlockName, QVariant userBlockID);
	void getExchangeNameOrID(int Dir, COMREF &exchange, QString &strExcnage);
};

#endif // CSHEETBLOCK_H
