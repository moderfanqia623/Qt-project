#include "widget.h"
#include <QMessageBox>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    // resize(300, 200); // 定义窗口大小
    this->setGeometry(600, 300, 300, 200); // 定义窗口在屏幕运行的坐标位置、大小
    isShow = false;

    // 创建控件
    btn = new QPushButton("点击显示 Hello", this);   // 按钮
    edit = new QLineEdit(this);                         // 文本框

    // 按钮与文本框呈水平布局
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(btn);
    layout->addWidget(edit);
    layout->setSpacing(20); // 设置控件间距
    layout->setContentsMargins(30,30,30,30); // 窗口边距

    // 信号槽绑定
    connect(btn, &QPushButton::clicked, this, &Widget::showText); // Qt5写法
    // connect(btn, SIGNAL(clicked()), this, SLOT(showText()));   // Qt4写法
}

// 槽函数实现
void Widget::showText()
{
    if(!isShow) {
        edit->setText("Hello"); // 给文本框赋值
        btn->setText("点击清除 Hello");
        isShow = true;
    } else {
        edit->clear();          // 清除文本框内容
        btn->setText("点击显示 Hello");
        isShow = false;
    }
}

Widget::~Widget()
{
    delete btn;
}
