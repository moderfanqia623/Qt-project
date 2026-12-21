#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>   // 用于建立TCP连接并传输数据信息
#include <QtNetwork>    // 提供开发TCP/IP客户端和服务端的类

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

private:
    QTcpServer *tcpserver;
    QTcpSocket *tcpsocket = nullptr;
    QString GetLocalIpAddress();    // 获取本机的IP地址

private slots:
    void clientConnect();
    void clientDisconnect();
    void socketReadData();
    void newConnect();

    void on_pushButton_Start_clicked();
    void on_pushButton_Stop_clicked();
    void on_pushButton_Send_clicked();

    // void OnSocketStateChanged(QAbstractSocket::SocketState state);

protected:
    void closeEvent(QCloseEvent *e);

};
#endif // MAINWINDOW_H
