#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("颜色对话框测试");

    glayout = new QGridLayout(this); // 布局对象

    colorButton = new QPushButton("调用颜色对话框");
    colorFrame = new QFrame;

    colorFrame->setFrameShape(QFrame::Box); // 设置形状
    colorFrame->setAutoFillBackground(true); // 填充背景处理

    glayout->addWidget(colorButton,0,0);
    glayout->addWidget(colorFrame,1,0);

    // 信号槽连接
    connect(colorButton, &QPushButton::clicked, this, &Dialog::displaycolorFunc);

}

Dialog::~Dialog() {}

void Dialog::displaycolorFunc()
{
    QColor colorValues = QColorDialog::getColor(Qt::red);

    if(colorValues.isValid())
    {
        colorFrame->setPalette(QPalette(colorValues));
    }
}
