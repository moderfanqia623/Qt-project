#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("TcpServer");

    QString ip = GetLocalIpAddress();
    ui->comboBoxIP->addItem(ip);

    tcpserver = new QTcpServer(this);
    connect(tcpserver, &QTcpServer::newConnection, this, &MainWindow::newConnect);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_Start_clicked()
{
    QString ip = ui->comboBoxIP->currentText();
    qint64 port = ui->spinBoxPort->value();

    QHostAddress address(ip);
    tcpserver->listen(address, port);

    ui->plainTextEdit_DispMsg->appendPlainText("----------开始监听----------");
    ui->plainTextEdit_DispMsg->appendPlainText("服务器地址：" + tcpserver->serverAddress().toString());
    ui->plainTextEdit_DispMsg->appendPlainText("服务器端口：" + QString::number(tcpserver->serverPort()));

    ui->pushButton_Start->setEnabled(false);
    ui->pushButton_Stop->setEnabled(true);
}


void MainWindow::on_pushButton_Stop_clicked()
{
    if(tcpserver->isListening())
    {
        tcpserver->close();
        ui->plainTextEdit_DispMsg->appendPlainText("服务器停止监听");
        ui->pushButton_Start->setEnabled(true);
        ui->pushButton_Stop->setEnabled(false);
    }
}


void MainWindow::on_pushButton_Send_clicked()
{
    // 发送消息前先检查是否有客户端连接，防止socket为空时调用write崩溃
    if(!tcpsocket || tcpsocket->state() != QTcpSocket::ConnectedState)
    {
        ui->plainTextEdit_DispMsg->appendPlainText("无客户端连接，发送失败");
        ui->lineEdit_InputMsg->clear();
        return;
    }

    QString msg = ui->lineEdit_InputMsg->text();
    if(msg.isEmpty()) return;
    ui->plainTextEdit_DispMsg->appendPlainText("[out]:" + msg);

    ui->lineEdit_InputMsg->clear();

    QByteArray str = msg.toUtf8();
    str.append("\n");
    tcpsocket->write(str);
}

QString MainWindow::GetLocalIpAddress()
{
    QString hostname = QHostInfo::localHostName();
    QHostInfo hostinfo = QHostInfo::fromName(hostname);

    QString localip = "";
    QList<QHostAddress> addresslist = hostinfo.addresses();
    if(!addresslist.isEmpty())
    {
        for(int i=0; i<addresslist.count(); i++)
        {
            QHostAddress addrhost = addresslist.at(i);
            if(QAbstractSocket::IPv4Protocol == addrhost.protocol())
            {
                localip = addrhost.toString();
                break;
            }
        }
    }

    return localip;
}

void MainWindow::clientConnect()
{
    ui->plainTextEdit_DispMsg->appendPlainText("**********客户端socket连接**********");
    ui->plainTextEdit_DispMsg->appendPlainText("**********peer address:" + tcpsocket->peerAddress().toString() + "**********");
    ui->plainTextEdit_DispMsg->appendPlainText("**********peer port:" + QString::number(tcpsocket->peerPort()) + "**********");
}

void MainWindow::clientDisconnect()
{
    ui->plainTextEdit_DispMsg->appendPlainText("**********客户端socket断开连接**********");
    tcpsocket->deleteLater();
    tcpsocket = nullptr;
}

void MainWindow::socketReadData()
{
    while(tcpsocket->canReadLine())
    {
        ui->plainTextEdit_DispMsg->appendPlainText("[in]:" + tcpsocket->readLine());
    }
}

void MainWindow::newConnect()
{
    tcpsocket = tcpserver->nextPendingConnection();

    // connect(tcpsocket, &QTcpSocket::connected, this, &MainWindow::clientConnect);
    clientConnect();
    connect(tcpsocket, &QTcpSocket::disconnected, this, &MainWindow::clientDisconnect);
    connect(tcpsocket, &QTcpSocket::readyRead, this, &MainWindow::socketReadData);
    // connect(tcpsocket, &QTcpSocket::stateChanged, this, &MainWindow::OnSocketStateChanged);
}

// void MainWindow::OnSocketStateChanged(QAbstractSocket::SocketState state)
// {
//     QString info;
//     switch(state)
//     {
//     case QAbstractSocket::UnconnectedState: info = "套接字断开"; break;
//     case QAbstractSocket::ConnectedState:
//         info = "套接字正常连接";
//         break;
//     case QAbstractSocket::ConnectingState: info = "正在建立连接"; break;
//     case QAbstractSocket::ClosingState: info = "正在关闭连接"; break;
//     default: info = "未知状态";
//     }

//     ui->plainTextEdit_DispMsg->appendPlainText("套接字状态变更：" + info);
// }

void MainWindow::closeEvent(QCloseEvent *e)
{
    if(tcpserver->isListening())
    {
        tcpserver->close();
    }

    e->accept();
}

