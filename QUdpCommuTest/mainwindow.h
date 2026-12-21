#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUdpSocket>
#include <QtNetwork>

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

private slots:
    void on_pushButtonStart_clicked();
    void on_pushButtonStop_clicked();
    void on_pushButtonSendMsg_clicked();
    void on_pushButtonBroadcastMsg_clicked();

private:
    Ui::MainWindow *ui;

public:
    QUdpSocket *udpsocket;
    QString getLocalIpAddress();   // 获取本机IP地址

private slots:
    void socketReadyReadData();    // 读取socket传输数据信息
};
#endif // MAINWINDOW_H
