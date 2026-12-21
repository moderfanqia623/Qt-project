#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("获取文件属性测试");

    labelfilename = new QLabel("文件路径名称：");
    lineeditfilename = new QLineEdit;
    buttongetfilename = new QPushButton("选择文件...");

    // 文件大小
    labelfilesize = new QLabel("文件大小：");
    lineeditfilesize = new QLineEdit;

    // 文件创建时间
    labelfilecreatetime = new QLabel("文件创建时间：");
    lineeditfilecreatetime = new QLineEdit;

    // 文件最后修改时间
    labelfilemodifytime = new QLabel("文件最后修改时间：");
    lineeditfilemodifytime = new QLineEdit;

    // 文件最后访问时间
    labelfileaccesstime = new QLabel("文件最后访问时间：");
    lineeditfileaccesstime = new QLineEdit;

    // 文件属性以及对应复选按钮
    labelfileattribute = new QLabel("文件属性：");
    checkboxisfile = new QCheckBox("文件");
    checkboxishide = new QCheckBox("隐藏属性");
    checkboxisreadable = new QCheckBox("只读属性");
    checkboxiswritable = new QCheckBox("只写属性");
    checkboxisexecute = new QCheckBox("执行权限");
    buttongetfileinfo = new QPushButton("获取文件属性的全部数据信息");

    connect(buttongetfilename, &QPushButton::clicked, this, &Dialog::getFileNamePathAndName);
    connect(buttongetfileinfo, &QPushButton::clicked, this, &Dialog::getFileAttibuteInfo);


    // 控件布局
    QGridLayout *glayout = new QGridLayout;
    glayout->addWidget(labelfilename,0,0);
    glayout->addWidget(lineeditfilename,0,1);
    glayout->addWidget(buttongetfilename,0,2);

    glayout->addWidget(labelfilesize,1,0);
    glayout->addWidget(lineeditfilesize,1,1,1,2);

    glayout->addWidget(labelfilecreatetime,2,0);
    glayout->addWidget(lineeditfilecreatetime,2,1,1,2);

    glayout->addWidget(labelfilemodifytime,3,0);
    glayout->addWidget(lineeditfilemodifytime,3,1,1,2);

    glayout->addWidget(labelfileaccesstime,4,0);
    glayout->addWidget(lineeditfileaccesstime,4,1,1,2);

    QHBoxLayout *hlayout = new QHBoxLayout;
    hlayout->addWidget(labelfileattribute);
    hlayout->addStretch();

    QHBoxLayout *hlayoutcheckboxes = new QHBoxLayout;
    hlayoutcheckboxes->addWidget(checkboxisfile);
    hlayoutcheckboxes->addWidget(checkboxishide);
    hlayoutcheckboxes->addWidget(checkboxisreadable);
    hlayoutcheckboxes->addWidget(checkboxiswritable);
    hlayoutcheckboxes->addWidget(checkboxisexecute);

    QHBoxLayout *hlayoutgetbtn = new QHBoxLayout;
    hlayoutgetbtn->addWidget(buttongetfileinfo);

    // 窗口显示布局
    QVBoxLayout *vlayout = new QVBoxLayout(this);
    vlayout->addLayout(glayout);
    vlayout->addLayout(hlayout);
    vlayout->addLayout(hlayoutcheckboxes);
    vlayout->addLayout(hlayoutgetbtn);


}

Dialog::~Dialog() {}

void Dialog::getFileNamePathAndName()
{
    QString filepathandname;
    filepathandname = QFileDialog::getOpenFileName(this, "打开文件对话框", "/", "files(*)");
    lineeditfilename->setText(filepathandname);
}

void Dialog::getFileAttibuteInfo()
{
    QString strfile = lineeditfilename->text();
    QFileInfo qfi(strfile);
    qint64 filesize = qfi.size();   // 文件大小
    QDateTime createtime = qfi.birthTime(); //文件创建时间
    QDateTime lastmodifiedtime = qfi.lastModified(); //文件最后修改时间
    QDateTime lastreadtime = qfi.lastRead(); //文件最后访问时间
    bool boolisfile = qfi.isFile();
    bool boolishide = qfi.isHidden();
    bool boolisread = qfi.isReadable();
    bool booliswrite = qfi.isWritable();
    bool boolisexec = qfi.isExecutable();

    lineeditfilesize->setText(QString::number(filesize));
    lineeditfilecreatetime->setText(createtime.toString());
    lineeditfilemodifytime->setText(lastmodifiedtime.toString());
    lineeditfileaccesstime->setText(lastreadtime.toString());
    checkboxisfile->setCheckState(boolisfile ? Qt::Checked:Qt::Unchecked);
    checkboxishide->setCheckState(boolishide ? Qt::Checked:Qt::Unchecked);
    checkboxisreadable->setCheckState(boolisread ? Qt::Checked:Qt::Unchecked);
    checkboxiswritable->setCheckState(booliswrite ? Qt::Checked:Qt::Unchecked);
    checkboxisexecute->setCheckState(boolisexec ? Qt::Checked:Qt::Unchecked);
}
