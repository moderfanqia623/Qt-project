#include "dialog.h"
#include "./ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    icount = 0;

    tcpserver = new Server(this);
    // 无参listen()，等价于listen(QHostAddress::Any, 0)
    // 代表监听本机所有网卡IP，并且自动分配一个当前空闲未被占用的端口
    if(!tcpserver->listen())
    {
        QMessageBox::critical(this, tr("提示"), tr("多线程服务器启动失败").arg(tcpserver->errorString()));
        close();
        return;
    }
    ui->lineEditServerPort->setText(tr("%1").arg(tcpserver->serverPort()));
    connect(ui->pushButtonExit, &QPushButton::clicked, this, &QDialog::close);
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::showicount()
{
    ui->lineEditCount->setText(tr("客户端请求%1次").arg(++icount));
}
