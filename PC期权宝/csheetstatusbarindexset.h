#ifndef CSHEETSTATUSBARINDEXSET_H
#define CSHEETSTATUSBARINDEXSET_H

#include "csheetblock.h"
#include "QBaseDlg.h"
#include "dataface.h"

#include <QTableView>
#include <QMap>
#include <QHash>
#include <QPoint>
#include <QVector>

class QModelIndex;
class QItemSelection;
class QPushButton;
class QLabel;

namespace Ui {
class CSheetStatusBarIndexSet;
}

class CSheetStatusBarIndexSet : public CSysConfigSubBaseDlg
{
    Q_OBJECT

public:
    explicit CSheetStatusBarIndexSet(QWidget *parent = nullptr);
    ~CSheetStatusBarIndexSet();
    void restoreDefault();
    void setStandaloneMode(bool standalone);
public slots:
    void slotSave() override;
    void slotComboBoxCurrentIndexChanged(int index);//市场选择切换
    void slotComboBoxEditTextChanged(const QString& text);//指数搜索
    void slotBtnClicked();                          //按钮点击统一槽

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    Ui::CSheetStatusBarIndexSet *ui;

    void loadConfig() override;
    void refreshList(int marketId);
    void applyAvailableIndexFilter();
    bool matchesSearchText(const TableItem& item) const;
    QString sanitizeSearchText(const QString& text) const;
    void loadIndexItems(QTableView* pList, int ID);
    bool loadDefaultIndex(QTableView* pList, int ID);
    void setTableDefaultIndex(QTableView* pList, unsigned char exchange, const QString& code, const QString& fallbackName);
    QTableView* rightTableForButton(QPushButton* pButton) const;

    // 弹框级唯一选中态
    void initStatusTableInteraction();
    void registerStatusTable(QTableView* pTableView);
    void setActiveStatusRow(QTableView* pTableView, int row);
    void handleStatusTableSelectionChanged(QTableView* pTableView, const QItemSelection& selected);
    void clearActiveStatusRow();
    void clearStatusTableSelection(QTableView* pTableView) const;
    void updateSelectedAvailableItem(int row);
    void clearSelectedAvailableItem();
    TableItem currentAvailableItemForAdd();
    void resetRightTableScroll(QTableView* pTableView) const;
    bool isStatusTable(QTableView* pTableView) const;
    bool isRightTable(QTableView* pTableView) const;

    // 右侧已添加指数行操作按钮
    void initOperationButtonsForTable(QTableView* pTableView);
    void updateOperationButtonsForMouse(QTableView* pTableView, const QPoint& pos);
    void setOperationButtonTarget(QTableView* pTableView, int row);
    void clearOperationButtonTarget();
    void restoreOperationButtonsToActiveRow();
    void updateOperationButtons(QTableView* pTableView, const QModelIndex& index = QModelIndex());
    void hideOperationButtons(QTableView* pTableView);
    void hideAllOperationButtons();
    bool isCursorOverOperationButtons(QTableView* pTableView) const;
    void handleOperationButtonClicked(int operation);
    void ensureOperationTipLabel();
    void showOperationTip(QPushButton* button);
    void hideOperationTip();
    QRect operationTargetRowRect(QTableView* pTableView) const;
    void showMaxIndexCountTip(QWidget* anchor) const;

private:
    struct OperationButtons {
        QPushButton* up = nullptr;
        QPushButton* down = nullptr;
        QPushButton* remove = nullptr;
    };

	QMap<QString, QString>	m_initSetConfig;	// 初始读文件的内容，用于退出时判断内容是否有变化
    QHash<QTableView*, OperationButtons> m_operationButtons;
    QVector<QTableView*> m_statusTables;
    QVector<QTableView*> m_rightTables;
    QTableView* m_activeTable = nullptr;
    int m_activeRow = -1;
    QTableView* m_operationTable = nullptr;
    int m_operationRow = -1;
    QLabel* m_operationTipLabel = nullptr;
    bool m_syncingSelection = false;
    QVector<TableItem> m_availableIndexItems;
    TableItem m_selectedAvailableItem;
    bool m_hasSelectedAvailableItem = false;
    int m_currentMarketId = -1;
    QString m_filterText;

private:
	bool checkDataValid() override;
};

#endif // CSHEETSTATUSBARINDEXSET_H
