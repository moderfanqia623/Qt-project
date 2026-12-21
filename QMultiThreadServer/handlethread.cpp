#include "handlethread.h"

HandleThread::HandleThread(int socketdescriptor, QObject *parent) : QThread(parent), socketdescriptor(socketdescriptor)
{

}

void HandleThread::run()    // 通过start()调用run()执行
{
    QTcpSocket tcpsocket;
    if(!tcpsocket.setSocketDescriptor(socketdescriptor))
    {
        emit error(tcpsocket.error());
        return;
    }

    emit newClientConnect();

    QByteArray blocks;
    QDataStream out(&blocks, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_5);
    tcpsocket.write(blocks);
    tcpsocket.disconnectFromHost();
    tcpsocket.waitForDisconnected();
}


