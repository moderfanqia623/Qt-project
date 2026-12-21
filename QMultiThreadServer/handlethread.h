#ifndef HANDLETHREAD_H
#define HANDLETHREAD_H

#include <QThread>
#include <QTcpSocket>   // 建立TCP连接并传输数据流
#include <QtNetwork>    // 用于TCP/IP客户端和服务器
#include <QByteArray>   // 字节数组
#include <QDataStream>

class HandleThread : public QThread
{
    Q_OBJECT
public:
    HandleThread(int socketdescriptor, QObject *parent=nullptr);

    void run();

signals:
    void error(QTcpSocket::SocketError socketerror);
    void newClientConnect();

private:
    int socketdescriptor;
};

#endif // HANDLETHREAD_H
