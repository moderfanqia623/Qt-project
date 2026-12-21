#include "dialog.h"
#include "./ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    setWindowTitle("TCP客户端测试");

    // connect(ui->pushButtonRequest, &QPushButton::clicked, this, &Dialog::opeexic);
    connect(ui->pushButtonExit, &QPushButton::clicked, this, &Dialog::close);

    tcpsocket = new QTcpSocket(this);
    connect(tcpsocket, &QTcpSocket::errorOccurred, this, &Dialog::dispError);
    ui->lineEditServerPort->setFocus();
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::on_pushButtonRequest_clicked()
{
    opeexic();
    ui->pushButtonRequest->setEnabled(!ui->lineEditServerIP->text().isEmpty() && !ui->lineEditServerPort->text().isEmpty());
}

void Dialog::dispError(QAbstractSocket::SocketError socketerror)
{
    switch (socketerror) {
    case QAbstractSocket::RemoteHostClosedError:    // 远程主机关闭连接
        QMessageBox::information(this, "提示", "远程主机关闭连接", QMessageBox::Yes);
        break;
    case QAbstractSocket::HostNotFoundError:    // 找不到主机地址
        QMessageBox::information(this, "提示", "找不到主机地址", QMessageBox::Yes);
        break;
    case QAbstractSocket::ConnectionRefusedError:   // 连接被拒绝或超时
        QMessageBox::information(this, "提示", "连接被拒绝或超时", QMessageBox::Yes);
        break;
    default:
        QMessageBox::information(this, "提示", tr("发生错误：").arg(tcpsocket->errorString()), QMessageBox::Yes);
        break;
    }

    ui->pushButtonRequest->setEnabled(true);
}

void Dialog::opeexic()
{
    ui->lineEditServerIP->setEnabled(false);
    tcpsocket->abort(); // 取消之前已有的连接

    tcpsocket->connectToHost(ui->lineEditServerIP->text(), ui->lineEditServerPort->text().toInt());
}
