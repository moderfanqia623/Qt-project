#include "cstatusbarindexsetdialog.h"
#include "csheetstatusbarindexset.h"
#include "QBaseDlg.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>
#include <QShortcut>
#include <QVBoxLayout>
#include <QWidget>

#if defined(Q_CC_MSVC)
#pragma execution_character_set("utf-8")
#endif

// Standalone dialog for editing the status-bar index columns.
CStatusBarIndexSetDialog::CStatusBarIndexSetDialog(QWidget* parent)
    : QDialog(parent)
{
    // Borderless modal window; title and border styles are provided by QSS.
    setObjectName("StatusBarIndexSetDialog");
    setWindowTitle(QString::fromWCharArray(L"\u6307\u6570\u8bbe\u7f6e"));
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
    setModal(true);
    setFixedSize(648, 598);

    // Custom title bar.
    m_titleBar = new QWidget(this);
    m_titleBar->setObjectName("StatusIndexTitleBar");

    m_titleLabel = new QLabel(QString::fromWCharArray(L"\u6307\u6570\u8bbe\u7f6e"), m_titleBar);
    m_titleLabel->setObjectName("StatusIndexTitleLabel");

    m_titleCloseButton = new QPushButton(m_titleBar);
    m_titleCloseButton->setObjectName("StatusIndexTitleCloseBtn");

    QHBoxLayout* titleLayout = new QHBoxLayout(m_titleBar);
    titleLayout->setContentsMargins(8, 0, 0, 0);
    titleLayout->setSpacing(0);
    titleLayout->addWidget(m_titleLabel);
    titleLayout->addStretch();
    titleLayout->addWidget(m_titleCloseButton);

    // Separator lines are styled by QSS.
    QFrame* titleBottomLine = new QFrame(this);
    titleBottomLine->setObjectName("StatusIndexTitleBottomLine");
    titleBottomLine->setFrameShape(QFrame::NoFrame);

    QFrame* bottomSeparatorLine = new QFrame(this);
    bottomSeparatorLine->setObjectName("StatusIndexBottomSeparatorLine");
    bottomSeparatorLine->setFrameShape(QFrame::NoFrame);

    // Main settings page in standalone layout mode.
    m_sheet = new CSheetStatusBarIndexSet(this);
    m_sheet->setStandaloneMode(true);

    // Bottom action buttons. Apply validates and writes user config.
    m_restoreButton = new QPushButton(QString::fromWCharArray(L"\u6062\u590d\u9ed8\u8ba4"), this);
    m_restoreButton->setObjectName("StatusIndexRestoreBtn");

    m_cancelButton = new QPushButton(QString::fromWCharArray(L"\u53d6\u6d88"), this);
    m_cancelButton->setObjectName("StatusIndexCancelBtn");

    m_applyButton = new QPushButton(QString::fromWCharArray(L"\u5e94\u7528"), this);
    m_applyButton->setObjectName("StatusIndexApplyBtn");

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->setContentsMargins(15, 0, 13, 18);
    buttonLayout->setSpacing(0);
    buttonLayout->addWidget(m_restoreButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_cancelButton);
    buttonLayout->addSpacing(12);
    buttonLayout->addWidget(m_applyButton);

    // Compose title, content, separator, and buttons.
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(1, 1, 1, 1);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(m_titleBar);
    mainLayout->addWidget(titleBottomLine);
    mainLayout->addWidget(m_sheet);
    mainLayout->addWidget(bottomSeparatorLine);
    mainLayout->addSpacing(18);
    mainLayout->addLayout(buttonLayout);
    setLayout(mainLayout);

    QShortcut* escShortcut = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    escShortcut->setContext(Qt::WindowShortcut);

    connect(escShortcut, &QShortcut::activated, this, &CStatusBarIndexSetDialog::closeWithoutSave);
    connect(m_titleCloseButton, &QPushButton::clicked, this, &CStatusBarIndexSetDialog::closeWithoutSave);
    connect(m_restoreButton, &QPushButton::clicked, this, &CStatusBarIndexSetDialog::slotRestoreDefault);
    connect(m_cancelButton, &QPushButton::clicked, this, &CStatusBarIndexSetDialog::closeWithoutSave);
    connect(m_applyButton, &QPushButton::clicked, this, &CStatusBarIndexSetDialog::slotApply);
}

void CStatusBarIndexSetDialog::closeWithoutSave()
{
    reject();
}

// Validate and save when Apply is clicked.
void CStatusBarIndexSetDialog::slotApply()
{
    CSysConfigSubBaseDlg* sheet = m_sheet;
    if (sheet && !sheet->checkDataValid()) {
        return;
    }

    if (m_sheet) {
        m_sheet->slotSave();
    }
    accept();
}

// Reset page content to defaults; config is written only after Apply.
void CStatusBarIndexSetDialog::slotRestoreDefault()
{
    if (m_sheet) {
        m_sheet->restoreDefault();
    }
}

void CStatusBarIndexSetDialog::keyPressEvent(QKeyEvent* event)
{
    if (event && event->key() == Qt::Key_Escape) {
        event->accept();
        closeWithoutSave();
        return;
    }

    QDialog::keyPressEvent(event);
}

// Start manual dragging from the custom title bar.
void CStatusBarIndexSetDialog::mousePressEvent(QMouseEvent* event)
{
    if (event && event->button() == Qt::LeftButton && m_titleBar && m_titleBar->geometry().contains(event->pos())) {
        m_dragging = true;
        m_dragPosition = event->globalPos() - frameGeometry().topLeft();
        event->accept();
        return;
    }

    QDialog::mousePressEvent(event);
}

// Move the dialog while dragging the title bar.
void CStatusBarIndexSetDialog::mouseMoveEvent(QMouseEvent* event)
{
    if (event && m_dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPos() - m_dragPosition);
        event->accept();
        return;
    }

    QDialog::mouseMoveEvent(event);
}

// End dragging on mouse release.
void CStatusBarIndexSetDialog::mouseReleaseEvent(QMouseEvent* event)
{
    m_dragging = false;
    QDialog::mouseReleaseEvent(event);
}
