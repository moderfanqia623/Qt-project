#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("FileDialog类（文件对话框测试）");

    // 创建控件
    FileNameLabel = new QLabel("文件名称：");
    FileNameLineEdit = new QLineEdit;
    FileButton = new QPushButton("选择...");

    FileSizeLabel = new QLabel("文件大小：");
    FileSizeLabelLineEdit = new QLineEdit;

    GetFileInforButton = new QPushButton("获取文件大小信息");
    // 初始化：当未选择文件时，按钮禁用
    GetFileInforButton->setEnabled(false);

    // 排列布局
    QGridLayout *glayout = new QGridLayout;
    glayout->addWidget(FileNameLabel,0,0);
    glayout->addWidget(FileNameLineEdit,0,1);
    glayout->addWidget(FileButton,0,2);

    glayout->addWidget(FileSizeLabel,1,0);
    glayout->addWidget(FileSizeLabelLineEdit,1,1,1,2);

    QHBoxLayout *hlayout = new QHBoxLayout;
    hlayout->addWidget(GetFileInforButton);

    // 显示控件
    QVBoxLayout *vlayout = new QVBoxLayout(this);
    vlayout->addLayout(glayout);
    vlayout->addLayout(hlayout);

    // 连接信号槽
    connect(FileButton, &QPushButton::clicked, this, &Dialog::GetFileInfoFunc);
    connect(GetFileInforButton, &QPushButton::clicked, this, &Dialog::GetFileSizeFunc);
}

Dialog::~Dialog() {}


void Dialog::GetFileInfoFunc() // 用于打开文件
{
    QString strFileName = QFileDialog::getOpenFileName(this,"打开","/","Files(*)");
    FileNameLineEdit->setText(strFileName);

    // // 选择文件后自动计算文件大小并显示
    // QFileInfo fileinfo(strFileName);
    // qint64 FileSize = fileinfo.size();
    // FileSizeLabelLineEdit->setText(QString::number(FileSize));

    // 如果路径非空则启用按钮，空则禁用按钮
    if(!strFileName.isEmpty())
    {
        GetFileInforButton->setEnabled(true);
    } else
    {
        GetFileInforButton->setEnabled(true);
        FileSizeLabelLineEdit->clear(); // 清空旧文件大小数据
    }
}

void Dialog::GetFileSizeFunc() // 用于获取文件大小
{
    // 获取编辑框控件里面的文件路径
    QString strFileNames = FileNameLineEdit->text();

    QFileInfo fileinfo(strFileNames);
    qint64 FileSize = fileinfo.size();
    FileSizeLabelLineEdit->setText(QString::number(FileSize));
}
