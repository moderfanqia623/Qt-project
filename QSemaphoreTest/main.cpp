#include <QCoreApplication>
#include <QSemaphore>
#include <QThread>
#include <QTime>
#include <iostream>

const int datasize = 10;
const int buffersize = 1;

QSemaphore freespace(buffersize);
QSemaphore usedspace(0);

class producer : public QThread     // 生产者
{
protected:
    void run()
    {
        srand(QTime(0,0,0).secsTo(QTime::currentTime()));
        srand(NULL);

        for(int i=0; i<datasize; i++)
        {
            freespace.acquire();    // 申请资源
            std::cerr << i << ": producer-->" << std::endl;
            usedspace.release();    // 释放资源
        }
    }
};

class consumers : public QThread
{
protected:
    void run()
    {
        for(int i=0; i<datasize; i++)
        {
            usedspace.acquire();    // 申请资源
            std::cerr << i << ": consumers-->" << std::endl;
            freespace.release();    // 释放资源
        }
    }
};

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    producer p;
    consumers c;
    p.start();
    c.start();
    p.wait();
    c.wait();

    return a.exec();
}
