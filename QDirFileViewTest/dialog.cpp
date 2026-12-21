#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    resize(500, 350);
    setWindowTitle("QDir类控件测试");

    filelineedit = new QLineEdit("/");
    filelistwidget = new QListWidget;

    glayout = new QVBoxLayout(this);
    glayout->addWidget(filelineedit);
    glayout->addWidget(filelistwidget);

    // 编辑框输入后回车时触发
    connect(filelineedit, &QLineEdit::returnPressed, this, [this](){showDir();});
    // 列表项双击时触发
    connect(filelistwidget, &QListWidget::itemDoubleClicked, this, &Dialog::dispDir);

    QString root = "/";
    QDir rootDir(root);
    QStringList strlist;
    strlist << "*";

    QFileInfoList list = rootDir.entryInfoList(strlist);
    showFileInfoList(list);
}

Dialog::~Dialog() {}

void Dialog::showFileInfoList(QFileInfoList list)
{
    filelistwidget->clear();
    for(unsigned int i=0; i<list.count(); i++)
    {
        QFileInfo tempfileinfo = list.at(i);
        if(tempfileinfo.isDir())
        {
            QIcon ico("E:/Code/Qt/QDirFileViewTest/meterial/dir.png");
            QString filename = tempfileinfo.fileName();
            QListWidgetItem *temp = new QListWidgetItem(ico, filename);
            filelistwidget->addItem(temp);
        }else if(tempfileinfo.isFile())
        {
            QIcon ico("E:/Code/Qt/QDirFileViewTest/meterial/file.png");
            QString filename = tempfileinfo.fileName();
            QListWidgetItem *temp = new QListWidgetItem(ico, filename);
            filelistwidget->addItem(temp);
        }
    }
}

void Dialog::showDir()
{
    QString path = filelineedit->text();
    QDir dir = path; // QDir dir(path);
    showDir(dir); // 调用原有带参逻辑
}

void Dialog::showDir(QDir dir)
{
    QStringList strlist;
    strlist << "*";

    QFileInfoList fileinfolist = dir.entryInfoList(strlist, QDir::AllEntries, QDir::DirsFirst);

    showFileInfoList(fileinfolist);
}

void Dialog::dispDir(QListWidgetItem *item)
{
    QDir dir;
    QString str = item->text();

    dir.setPath(filelineedit->text());
    dir.cd(str);

    filelineedit->setText(dir.absolutePath());
    showDir(dir);
}
