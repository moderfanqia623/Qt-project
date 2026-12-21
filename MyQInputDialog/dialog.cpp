#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    resize(260, 110);
    setWindowTitle("标准对话框测试");

    // 布局
    glayout = new QGridLayout(this);

    inputstudentnobutton = new QPushButton("学生学号：");
    inputstudentnobuttonLineEdit = new QLineEdit("20220114092");

    inputstudentnamebutton = new QPushButton("学生姓名：");
    inputstudentnamebuttonLineEdit = new QLineEdit("小张");

    inputstudentsexbutton = new QPushButton("学生性别：");
    inputstudentsexbuttonLineEdit = new QLineEdit("男");

    inputstudentscorebutton = new QPushButton("学生分数：");
    inputstudentscorebuttonLineEdit = new QLineEdit("99");


    glayout->addWidget(inputstudentnobutton,0,0);
    glayout->addWidget(inputstudentnobuttonLineEdit,0,1);

    glayout->addWidget(inputstudentnamebutton,1,0);
    glayout->addWidget(inputstudentnamebuttonLineEdit,1,1);

    glayout->addWidget(inputstudentsexbutton,2,0);
    glayout->addWidget(inputstudentsexbuttonLineEdit,2,1);

    glayout->addWidget(inputstudentscorebutton,3,0);
    glayout->addWidget(inputstudentscorebuttonLineEdit,3,1);

    // 信号槽连接
    connect(inputstudentnobutton, &QPushButton::clicked, this, &Dialog::modifystudentno);
    connect(inputstudentnamebutton, &QPushButton::clicked, this, &Dialog::modifystudentname);
    connect(inputstudentsexbutton, &QPushButton::clicked, this, &Dialog::modifystudentsex);
    connect(inputstudentscorebutton, &QPushButton::clicked, this, &Dialog::modifystudentscore);

}

Dialog::~Dialog() {}

void Dialog::modifystudentno()
{
    bool ischecked;
    QString strText = QInputDialog::getText(this, "标准输入对话框", "请输入学号：",
                                            QLineEdit::Normal, inputstudentnobuttonLineEdit->text(), &ischecked);

    if(ischecked && !strText.isEmpty())
    {
        inputstudentnobuttonLineEdit->setText(strText);
    }
}

void Dialog::modifystudentname()
{
    bool ischecked;
    QString strText = QInputDialog::getText(this, "标准输入对话框", "请输入姓名：",
                                            QLineEdit::Normal, inputstudentnamebuttonLineEdit->text(), &ischecked);

    if(ischecked && !strText.isEmpty())
    {
        inputstudentnamebuttonLineEdit->setText(strText);
    }
}

void Dialog::modifystudentsex()
{
    QStringList strSexItems;
    strSexItems << "男" << "女";

    bool ischecked;
    QString strSexItem = QInputDialog::getItem(this, "标准输入对话框", "请选择性别：",
                                                strSexItems, 0, false, &ischecked);

    if(ischecked && !strSexItem.isEmpty())
    {
        inputstudentsexbuttonLineEdit->setText(strSexItem);
    }
}

void Dialog::modifystudentscore()
{
    bool ischecked;
    QString strText = QInputDialog::getText(this, "标准输入对话框", "请输入分数：",
                                            QLineEdit::Normal, inputstudentscorebuttonLineEdit->text(), &ischecked);

    if(ischecked && !strText.isEmpty())
    {
        // 判断是否为纯数字
        bool isNum;
        int score = strText.toInt(&isNum);
        if(!isNum)
        {
            QMessageBox::warning(this, tr("输入错误"), tr("请输入合法数字"));
            return;
        }

        // 判断数字是否在合理范围内 0-100
        if(score<0 || score>100)
        {
            QMessageBox::warning(this, tr("范围错误"), tr("分数必须在0~100之间"));
            return;
        }

        // 全部校验都通过后，赋值
        inputstudentscorebuttonLineEdit->setText(strText);
    }
}
