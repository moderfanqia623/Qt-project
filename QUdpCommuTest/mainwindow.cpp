#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QString ip = getLocalIpAddress();
    ui->comboBoxTargetIP->addItem(ip);  // 将IP地址显示到控件

    udpsocket = new QUdpSocket(this);   // 创建udp套接字
    connect(udpsocket, &QUdpSocket::readyRead, this, &MainWindow::socketReadyReadData);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButtonStart_clicked()
{
    quint16 port = ui->spinBoxBindPort->value();    // 拿到本机端口
    if(udpsocket->bind(port))
    {
        ui->plainTextEditDispMsg->appendPlainText("*****绑定成功*****");
        ui->plainTextEditDispMsg->appendPlainText("绑定的端口：" + QString::number(udpsocket->localPort()));
        ui->pushButtonStart->setEnabled(false);
        ui->pushButtonStop->setEnabled(true);
    } else
    {
        ui->plainTextEditDispMsg->appendPlainText("*****绑定失败*****");
    }
}


void MainWindow::on_pushButtonStop_clicked()
{
    udpsocket->abort(); // 接触绑定
    ui->pushButtonStart->setEnabled(true);
    ui->pushButtonStop->setEnabled(false);
    ui->plainTextEditDispMsg->appendPlainText("*****已解除端口绑定*****");
}


void MainWindow::on_pushButtonSendMsg_clicked()
{
    QString targetIpAddress = ui->comboBoxTargetIP->currentText();  // 获取目标IP地址
    QHostAddress targetaddress(targetIpAddress);                    // 转换值类型
    quint16 targetport = ui->spinBoxTargetPort->value();            // 获取目标端口
    QString msg = ui->lineEditInputMsg->text();                     // 获取文本输入框的消息

    QByteArray str = msg.toUtf8();
    udpsocket->writeDatagram(str, targetaddress, targetport);       // 发送数据报信息
    ui->plainTextEditDispMsg->appendPlainText("[out]: " + str);
    ui->lineEditInputMsg->clear();
    ui->lineEditInputMsg->setFocus();   // 将光标焦点定位到输入框控件
}


void MainWindow::on_pushButtonBroadcastMsg_clicked()
{
    quint16 targetport = ui->spinBoxTargetPort->value();            // 获取目标端口
    QString msg = ui->lineEditInputMsg->text();                     // 获取文本输入框的消息

    QByteArray str = msg.toUtf8();
    udpsocket->writeDatagram(str, QHostAddress::Broadcast, targetport);       // 发送数据报信息
    ui->plainTextEditDispMsg->appendPlainText("[broadcast]: " + str);
    ui->lineEditInputMsg->clear();
    ui->lineEditInputMsg->setFocus();   // 将光标焦点定位到输入框控件
}

QString MainWindow::getLocalIpAddress()
{
    // 根据主机名称获取IP地址
    QString hostname = QHostInfo::localHostName();
    QHostInfo hostinfo = QHostInfo::fromName(hostname);
    QString localIP = "";
    QList<QHostAddress> qlistaddress = hostinfo.addresses();
    if(!qlistaddress.isEmpty())
    {
        for(int i=0; i<qlistaddress.count(); i++)
        {
            QHostAddress hostaddr = qlistaddress.at(i);
            if(QAbstractSocket::IPv4Protocol == hostaddr.protocol())
            {
                localIP = hostaddr.toString();
                break;
            }
        }
    }

    return localIP;
}

void MainWindow::socketReadyReadData()
{
    // 读取接收到的数据包信息
    // hasPendingDatagrams() 此函数返回真，标识至少有一个数据包需要读取
    while(udpsocket->hasPendingDatagrams())
    {
        QByteArray datagrames;
        datagrames.resize(udpsocket->pendingDatagramSize());

        QHostAddress paddress;  // 发送方的地址
        quint16 pport;          // 发送方的端口

        // 通过readDatagram()函数读取数据报
        udpsocket->readDatagram(datagrames.data(), datagrames.size(), &paddress, &pport);

        QString strs = datagrames.data();
        QString peer = "[From ( " + paddress.toString() + "):(" + QString::number(pport) + ")]: ";
        ui->plainTextEditDispMsg->appendPlainText(peer + strs);
    }
}

