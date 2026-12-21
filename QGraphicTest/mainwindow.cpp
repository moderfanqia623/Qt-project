#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("图形绘制工具");
    drawWidget = new DrawWidget;
    setCentralWidget(drawWidget);   // 将刚才创建对象作为主窗口的中心窗口

    createToolBarFunc();    // 创建工具栏

    dispstyle();    // 初始化线风格
    drawWidget->setWidth(spinboxlabelwidth->value());   // 初始化线宽度
    drawWidget->setColor(Qt::black); // 初始化线颜色
}

MainWindow::~MainWindow() {}

void MainWindow::createToolBarFunc() //创建工具条
{
    QToolBar *toolBar = addToolBar("Tool");

    labelstyle = new QLabel("线型风格：");
    comboboxlabelstyle = new QComboBox;
    comboboxlabelstyle->addItem("SolidLine", static_cast<int>(Qt::SolidLine)); // 实线
    comboboxlabelstyle->addItem("DotLine", static_cast<int>(Qt::DotLine)); // 虚线
    connect(comboboxlabelstyle, &QComboBox::activated, this, &MainWindow::dispstyle);

    labelwidth = new QLabel("线型宽度：");
    spinboxlabelwidth = new QSpinBox;
    spinboxlabelwidth->setRange(1, 20);
    spinboxlabelwidth->setValue(2);   // 给一个初始值
    connect(spinboxlabelwidth, &QSpinBox::valueChanged, drawWidget, &DrawWidget::setWidth);

    labelcolor = new QLabel("线型颜色：");
    colorbutton = new QToolButton;
    QPixmap pixmap(20,20);
    pixmap.fill(Qt::black);
    colorbutton->setIcon(QIcon(pixmap));
    connect(colorbutton, &QToolButton::clicked, this, &MainWindow::dispcolor);

    clearbutton = new QToolButton;
    clearbutton->setText("清除");
    connect(clearbutton, &QToolButton::clicked, drawWidget, &DrawWidget::clearFunc);

    undobutton = new QToolButton;
    undobutton->setText("撤销");
    connect(undobutton, &QToolButton::clicked, drawWidget, &DrawWidget::undoFunc);

    savebutton = new QToolButton;
    savebutton->setText("保存为图片");
    connect(savebutton, &QToolButton::clicked, drawWidget, &DrawWidget::saveImage);

    toolBar->addWidget(labelstyle);
    toolBar->addWidget(comboboxlabelstyle);
    toolBar->addWidget(labelwidth);
    toolBar->addWidget(spinboxlabelwidth);
    toolBar->addWidget(labelcolor);
    toolBar->addWidget(colorbutton);
    toolBar->addWidget(clearbutton);
    toolBar->addWidget(undobutton);
    toolBar->addWidget(savebutton);
}

void MainWindow::dispstyle()
{
    drawWidget->setStyle(comboboxlabelstyle->itemData(comboboxlabelstyle->currentIndex(),Qt::UserRole).toInt());
}

void MainWindow::dispcolor()
{
    QColor color = QColorDialog::getColor(QColor(Qt::black), this);
    if(color.isValid())
    {
        drawWidget->setColor(color);
        QPixmap ps(20,20);
        ps.fill(color);
        // 将选择的颜色填充到按钮图标上
        colorbutton->setIcon(QIcon(ps));
    }
}
