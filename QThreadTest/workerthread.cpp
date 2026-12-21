#include "workerthread.h"

#include <QtDebug>

WorkerThread::WorkerThread(QObject *parent)
    : QThread{parent}
{}

void WorkerThread::run()
{
    while(1)
    {
        for(int i=0; i<5; i++)
        {
            qDebug() << i << i << i << i << i;
        }
    }
}
