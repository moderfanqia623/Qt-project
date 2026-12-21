#include <QCoreApplication>
#include <iostream>
#include <QMutex>
#include <QThread>

// 模拟售票类
class ticketsellers : public QObject
{
public:
    ticketsellers();
    ~ticketsellers();

public slots:
    void salefunc(); // 售票

public:
    int *tickets;    // 票
    QMutex *mutex;   // 互斥量
    std::string sellername; //售票员名字
};

ticketsellers::ticketsellers()
{
    mutex = NULL;
    tickets = 0;
}

ticketsellers::~ticketsellers()
{

}

void ticketsellers::salefunc()
{
    while(1)
    {
        mutex->lock();
        if(*tickets <= 0){
            mutex->unlock();
            break;
        }

        int cur = (*tickets)--;
        std::cout << sellername << ": " << cur << std::endl;
        mutex->unlock();

        QThread::msleep(1);
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int tickets = 100;
    QMutex mtx;

    // 创建“售票员”线程
    QThread th1;
    ticketsellers seller1;
    // 初始化类对象
    seller1.tickets = &tickets;
    seller1.mutex = &mtx;
    seller1.sellername = "seller Teses";
    // 将对象移动到线程
    seller1.moveToThread(&th1);

    // 创建“售票员”线程
    QThread th2;
    ticketsellers seller2;
    // 初始化类对象
    seller2.tickets = &tickets;
    seller2.mutex = &mtx;
    seller2.sellername = "seller Niko";
    // 将对象移动到线程
    seller2.moveToThread(&th2);

    // 创建“售票员”线程
    QThread th3;
    ticketsellers seller3;
    // 初始化类对象
    seller3.tickets = &tickets;
    seller3.mutex = &mtx;
    seller3.sellername = "seller Monesy";
    // 将对象移动到线程
    seller3.moveToThread(&th3);



    QObject::connect(&th1, &QThread::started, &seller1, &ticketsellers::salefunc);
    QObject::connect(&th2, &QThread::started, &seller2, &ticketsellers::salefunc);
    QObject::connect(&th3, &QThread::started, &seller3, &ticketsellers::salefunc);

    th1.start();
    th2.start();
    th3.start();

    th1.wait();
    th2.wait();
    th3.wait();

    return a.exec();
}
