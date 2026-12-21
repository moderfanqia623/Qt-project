#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    resize(320,150);

    glayout = new QGridLayout(this);

    displabel = new QLabel("请你选择一个消息框");

    questionbutton = new QPushButton("QuestionMsg");    // 问题消息对话框
    informationbutton = new QPushButton("InformationMsg"); // 信息消息对话框
    warningbutton = new QPushButton("WarningMsg");      // 警告消息对话框
    criticalbutton = new QPushButton("CriticalMsg");    // 错误消息对话框
    aboutbutton = new QPushButton("AboutMsg");          // 关于消息对话框
    aboutqtbutton = new QPushButton("AboutQtMsg");      // 关于qt消息对话框

    glayout->addWidget(displabel,0,0,1,2);
    glayout->addWidget(questionbutton,1,0);
    glayout->addWidget(informationbutton,1,1);
    glayout->addWidget(warningbutton,2,0);
    glayout->addWidget(criticalbutton,2,1);
    glayout->addWidget(aboutbutton,3,0);
    glayout->addWidget(aboutqtbutton,3,1);

    connect(questionbutton, &QPushButton::clicked, this, &Dialog::displayquestionMsg);
    connect(informationbutton, &QPushButton::clicked, this, &Dialog::displayinformationMsg);
    connect(warningbutton, &QPushButton::clicked, this, &Dialog::displaywarningMsg);
    connect(criticalbutton, &QPushButton::clicked, this, &Dialog::displaycriticalMsg);
    connect(aboutbutton, &QPushButton::clicked, this, &Dialog::displayaboutMsg);
    connect(aboutqtbutton, &QPushButton::clicked, this, &Dialog::displayaboutqtMsg);
}

Dialog::~Dialog() {}

void Dialog::displayquestionMsg()
{
    displabel->setText("Question QMessage Box");
    switch(QMessageBox::question(this, "Question消息框", "你充Q币吗？",
            QMessageBox::Ok|QMessageBox::Cancel/*按钮集合*/, QMessageBox::Ok/*这个意思是点击X关闭窗口后会选择Ok按钮，如果不填这个参数则默认选择Cancel*/))
    {
        case QMessageBox::Ok:
            displabel->setText("你选择了QuestionMsg命令按钮当中的button/Ok");
            break;
        case QMessageBox::Cancel:
            displabel->setText("你选择了QuestionMsg命令按钮当中的button/Cancel");
            break;
        default:
            break;
    }
}

void Dialog::displayinformationMsg()
{
    displabel->setText("Information QMessage Box");
    QMessageBox::information(this, "Information消息框", "Information消息框测试成功");
}

void Dialog::displaywarningMsg()
{
    displabel->setText("Warning QMessage Box");
    switch(QMessageBox::warning(this, "Warning消息框", "正在更改敏感数据区，请注意操作安全！",
            QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel/*按钮集合*/, QMessageBox::Save/*这个意思是点击X关闭窗口后会选择Ok按钮，如果不填这个参数则默认选择Cancel*/))
    {
    case QMessageBox::Save:
        displabel->setText("你选择了QuestionMsg命令按钮当中的button/Save");
        break;
    case QMessageBox::Discard:
        displabel->setText("你选择了QuestionMsg命令按钮当中的button/Discard");
        break;
    case QMessageBox::Cancel:
        displabel->setText("你选择了QuestionMsg命令按钮当中的button/Cancel");
        break;
    default:
        break;
    }
}

void Dialog::displaycriticalMsg()
{
    displabel->setText("Critical QMessage Box");
    QMessageBox::critical(this, "Critical消息框", "数据保存错误，请重新检查");
}

void Dialog::displayaboutMsg()
{
    displabel->setText("About QMessage Box");
    QMessageBox::about(this, "About消息框", "测试about消息框");
}

void Dialog::displayaboutqtMsg()
{
    displabel->setText("AboutQt QMessage Box");
    QMessageBox::aboutQt(this, "AboutQt消息框");
}
