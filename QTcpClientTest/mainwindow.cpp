#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("TcpClient");

    tcpclient = new QTcpSocket(this);
    QString ip = getLocalIP();
    ui->comboBoxIP->addItem(ip);

    connect(tcpclient, &QTcpSocket::connected, this, &MainWindow::connectFunc);
    connect(tcpclient, &QTcpSocket::disconnected, this, &MainWindow::disconnectFunc);
    connect(tcpclient, &QTcpSocket::readyRead, this, &MainWindow::socketReadData);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_Connect_clicked()
{
    QString addr = ui->comboBoxIP->currentText();
    quint16 port = ui->spinBoxPort->value();
    tcpclient->connectToHost(addr, port);
}


void MainWindow::on_pushButton_Disconnect_clicked()
{
    if(tcpclient->state() == QAbstractSocket::ConnectedState)
    {
        tcpclient->disconnectFromHost();
    }
}


void MainWindow::on_pushButton_Send_clicked()
{
    QString msg = ui->lineEdit_InputMsg->text();
    if(msg.isEmpty()) return;
    ui->plainTextEdit_DispMsg->appendPlainText("[out]:" + msg);
    ui->lineEdit_InputMsg->clear();

    QByteArray str = msg.toUtf8();
    str.append('\n');
    tcpclient->write(str);
}

QString MainWindow::getLocalIP()
{
    QString hostname = QHostInfo::localHostName();
    QHostInfo hostinfo = QHostInfo::fromName(hostname);

    QString localip = "";
    QList<QHostAddress> addlist = hostinfo.addresses();
    if(!addlist.isEmpty())
    {
        for(int i=0; i<addlist.count(); i++)
        {
            QHostAddress addhost = addlist.at(i);
            if(QAbstractSocket::IPv4Protocol == addhost.protocol())
            {
                localip = addhost.toString();
                break;
            }
        }
    }

    return localip;
}

void MainWindow::closeEvent(QCloseEvent *e)
{
    if(tcpclient->state() == QAbstractSocket::ConnectedState)
    {
        tcpclient->disconnectFromHost();
    }
    e->accept();
}

void MainWindow::connectFunc()
{
    ui->plainTextEdit_DispMsg->appendPlainText("**********已连接到服务器端**********");
    ui->plainTextEdit_DispMsg->appendPlainText("**********peer address:" + tcpclient->peerAddress().toString());
    ui->plainTextEdit_DispMsg->appendPlainText("**********peer port:" + QString::number(tcpclient->peerPort()));

    ui->pushButton_Connect->setEnabled(false);
    ui->pushButton_Disconnect->setEnabled(true);
}

void MainWindow::disconnectFunc()
{
    ui->plainTextEdit_DispMsg->appendPlainText("**********已断开与服务器端的连接**********");
    ui->pushButton_Connect->setEnabled(true);
    ui->pushButton_Disconnect->setEnabled(false);
}

void MainWindow::socketReadData()
{
    while(tcpclient->canReadLine())
    {
        ui->plainTextEdit_DispMsg->appendPlainText("[in]:" + tcpclient->readLine());
    }
}




