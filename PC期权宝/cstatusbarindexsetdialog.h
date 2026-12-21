#ifndef CSTATUSBARINDEXSETDIALOG_H
#define CSTATUSBARINDEXSETDIALOG_H

#include <QDialog>
#include <QPoint>

class CSheetStatusBarIndexSet;
class QLabel;
class QKeyEvent;
class QMouseEvent;
class QPushButton;
class QWidget;

class CStatusBarIndexSetDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CStatusBarIndexSetDialog(QWidget* parent = nullptr);
    ~CStatusBarIndexSetDialog() override = default;

private slots:
    void closeWithoutSave();
    void slotApply();
    void slotRestoreDefault();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QWidget* m_titleBar = nullptr;
    QLabel* m_titleLabel = nullptr;
    QPushButton* m_titleCloseButton = nullptr;
    CSheetStatusBarIndexSet* m_sheet = nullptr;
    QPushButton* m_restoreButton = nullptr;
    QPushButton* m_cancelButton = nullptr;
    QPushButton* m_applyButton = nullptr;
    QPoint m_dragPosition;
    bool m_dragging = false;
};

#endif // CSTATUSBARINDEXSETDIALOG_H
