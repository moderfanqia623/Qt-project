#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>

#include "handlethread.h"

class Dialog;

class Server : public QTcpServer
{
    Q_OBJECT
public:
    explicit Server(QObject *parent = 0);

signals:
    void clientCountAdd();

protected:
    // 当有NewConnection时触发这个函数
    void incomingConnection(int socketdescriptor);

    Dialog *dlgs;
};

#endif // SERVER_H
