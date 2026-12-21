#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QHostAddress>
#include <QHostInfo>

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
    QTcpSocket *tcpclient;  // 客户端套接字
    QString getLocalIP();   // 获取本机IP地址

protected:
    void closeEvent(QCloseEvent *e);

private slots:
    void connectFunc();
    void disconnectFunc();
    void socketReadData();

    void on_pushButton_Connect_clicked();
    void on_pushButton_Disconnect_clicked();
    void on_pushButton_Send_clicked();
};
#endif // MAINWINDOW_H
