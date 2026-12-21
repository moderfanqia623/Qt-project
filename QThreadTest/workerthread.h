#ifndef WORKERTHREAD_H
#define WORKERTHREAD_H

#include <QThread>

class WorkerThread : public QThread
{
public:
    explicit WorkerThread(QObject *parent = nullptr);

protected:
    void run();

};

#endif // WORKERTHREAD_H
