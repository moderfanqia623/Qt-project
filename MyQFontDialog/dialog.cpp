#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("字体对话框测试");

    glayout = new QGridLayout(this);

    fontbutton = new QPushButton("调用字体对话框");
    fontlineedit = new QLineEdit;
    fontlineedit->setText("莫得饭恰");

    glayout->addWidget(fontbutton,0,0);
    glayout->addWidget(fontlineedit,0,1);

    connect(fontbutton, &QPushButton::clicked, this, &Dialog::displayFontFunc);
}

Dialog::~Dialog() {}

void Dialog::displayFontFunc()
{
    bool ischecked;

    QFont font = QFontDialog::getFont(&ischecked);

    if(ischecked)
    {
        fontlineedit->setFont(font);
    }
}
