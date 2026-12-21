#include "server.h"
#include "dialog.h"

Server::Server(QObject *parent) : QTcpServer(parent)
{
    dlgs = (Dialog*)parent;
}

void Server::incomingConnection(int socketdescriptor)
{
    HandleThread *thread = new HandleThread(socketdescriptor, 0);
    connect(thread, &QThread::finished, dlgs, &Dialog::showicount);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater, Qt::DirectConnection);
    thread->start();    // 向操作系统申请创建内核线程，并自动执行 run()
}

