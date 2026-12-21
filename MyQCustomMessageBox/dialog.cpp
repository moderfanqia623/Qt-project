#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    resize(260, 90);
    setWindowTitle("自定义消息框测试");

    glayout = new QGridLayout(this);

    labelmsg = new QLabel("自定义消息框");
    msgbutton = new QPushButton("测试操作");

    labeldispmsg = new QLabel("未测试状态");

    glayout->addWidget(labelmsg,0,0);
    glayout->addWidget(msgbutton,0,1);
    glayout->addWidget(labeldispmsg,1,0,1,1);

    connect(msgbutton, &QPushButton::clicked, this, &Dialog::customMsg);
}

Dialog::~Dialog() {}

void Dialog::customMsg()
{
    QMessageBox cMsgBox;
    cMsgBox.setWindowTitle("自定义消息框");

    // 添加按钮
    QPushButton *yes = cMsgBox.addButton("YES", QMessageBox::ActionRole);
    QPushButton *no = cMsgBox.addButton("NO", QMessageBox::ActionRole);

    // 添加图标
    cMsgBox.setIconPixmap(QPixmap("E:\\Code\\Qt\\MyQCustomMessageBox\\gyrs.jpg"));
    cMsgBox.exec();

    // 判断用户点击的哪个按钮，显示对应信息
    if(cMsgBox.clickedButton() == yes)
    {
        labeldispmsg->setText("用户点击YES按钮");
    } else if(cMsgBox.clickedButton() == no)
    {
        labeldispmsg->setText("用户点击NO按钮");
    }
}
