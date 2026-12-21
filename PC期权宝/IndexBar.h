#ifndef INDEXBAR_H
#define INDEXBAR_H

#include <QString>
#include <QLabel>
#include <QHBoxLayout>
#include <QDialog>
#include "GlobalDef.h"
#include <vector>
#include "DataStd.h"
#include "QBaseView.h"
#include "FieldCtrl.h"
#include "MarketClient.h"
#include "QlWebWnd.h"
#include <QSize>
#include <QVector>

class DynamicColorLabel : public QLabel {
public:
    explicit DynamicColorLabel(const QString &text, QWidget *parent=nullptr, Qt::WindowFlags f=Qt::WindowFlags())
        : QLabel(text, parent, f)
    {
        setAlignment(Qt::AlignCenter);
    }

	void setUpDownFlag(unsigned int iFlag) {
		m_iUpDownFlag = iFlag;
	}

    void setMyText(const QString &Text) {
        MyText = Text;
		setText(Text);
    }

	unsigned int m_iUpDownFlag = 1;	// 0-降 1-平 2-升
    QString MyText;

protected:
    void paintEvent(QPaintEvent *event) override {
        QLabel::paintEvent(event);
        return;

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing); // 抗锯齿

        // 根据文本内容设置颜色
        if (2 == m_iUpDownFlag) {
            painter.setPen(QCOLOR_QT_RED_ALL_IN_ONE);	// 上涨
        } else if (0 == m_iUpDownFlag) {
            painter.setPen(QCOLOR_QT_GREEN_ALL_IN_ONE);	// 下跌
        } else {
            painter.setPen(QCOLOR_QT_TITLE_ALL_IN_ONE); // 默认颜色
        }

        // 绘制文本
        painter.drawText(rect(), alignment(), text());
    }

protected:
	QSize sizeHint() const override
	{
		return QLabel::sizeHint();
	}

	QSize minimumSizeHint() const override
	{
		return QLabel::minimumSizeHint();
	}
};

class CQPopupTrendView;
class QContextMenuEvent;
class QTimer;

class CQLIndexBar : public CQBaseView
{
    DECLARE_CREATENEW(CCommodityMmpTitle)
    Q_OBJECT
public:
    CQLIndexBar(CFunctionObj* pParent);
    virtual ~CQLIndexBar();

    virtual int StartUp(tagObjStartup* param);
    virtual int OnDataPrepared(const void *pParam);
    virtual int GetParam(unsigned int ulID, void *pParam);
	virtual void DrawView(QPainter* painter) override;

    void ReLayout();
    void InitIndex();
    void InitIndexData();
    void ReloadIndexConfig();
    void RestartIndexTimer();

    FIELD_STRPARAM m_field[4];
    typedef struct IndexCom
    {
        COMREF comm;
        TCHAR name[20];
    }IndexComref;
    vector<IndexComref> m_vecCom;
	vector<IndexComref> m_vecAddCom;

    void RequestInitData(unsigned char ex = 0xFF);

    COLORREF m_ViewBG;//视图背景颜色

    QHBoxLayout *m_layout = nullptr;
    QWidget* m_IndexColumnWidget[4] = { 0 };
    QLabel* m_IndexName[4] = {0};
	QLabel* m_IndexPrice[4] = {0};
	QLabel *m_IndexDela[4] = { 0 };
	QLabel *m_IndexDelaPercent[4] = { 0 };
	QLabel *m_IndexAmount[4] = { 0 };
	
    QLabel* m_TimeShow = nullptr;

    CQPopupTrendView	*m_pTrend = nullptr;
    int                 m_nCurIndex = -1;

private:
    int                 m_nLastHoverIndex;
    qint64              m_nHoverStartTime;
    QVector<QVector<IndexComref>> m_vecIndexCols;
    QVector<int>        m_vecCurShowIndex;
    QTimer              *m_timerChangeIndex = nullptr;

protected:
    CQPopupTrendView* GetTrendDlg();
    int hitTestIndex(const QPoint& pt) const;
    void appendIndex(IndexCom& commodity, unsigned char exchange, const char* code, const wchar_t* name);
    bool loadIndexFromConfig(IndexCom& commodity, int col, int row);
    void rebuildShowIndexes();
    void writeQuickIndexConfig(const QVector<IndexComref>& indexes, int targetColumn);
    QVector<IndexComref> quickIndexItems() const;
    void showOtherIndexDialog();
    void requestAllIndexData();
    void switchNextIndexPage();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    int QlWindowProc(UINT message, WPARAM wParam, LPARAM lParam) override;
protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override ;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void leaveEvent(QEvent *event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
    void keyPressEvent(QKeyEvent* keyEvent) override;

    //CQlWebCtrlWnd m_PreWebWnd;
};

#endif // INDEXBAR_H
