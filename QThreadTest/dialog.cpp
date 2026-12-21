#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("QThread线程操作测试");

    startbutton = new QPushButton("开 始");
    stopbutton = new QPushButton("停 止");
    exitbutton = new QPushButton("退 出");

    QHBoxLayout *hlayout = new QHBoxLayout(this);
    hlayout->addWidget(startbutton);
    hlayout->addWidget(stopbutton);
    hlayout->addWidget(exitbutton);

    connect(startbutton, &QPushButton::clicked, this, &Dialog::onSlotStart);
    connect(stopbutton, &QPushButton::clicked, this, &Dialog::onSlotStop);
    connect(exitbutton, &QPushButton::clicked, this, &Dialog::close);
}

Dialog::~Dialog() {}


void Dialog::onSlotStart()
{
    for(int i=0; i<MAXSIZE; i++)
    {
        workerthread[i] = new WorkerThread();
    }

    for(int i=0; i<MAXSIZE; i++)
    {
        workerthread[i]->start();
    }

    startbutton->setEnabled(false);
    stopbutton->setEnabled(true);
}

void Dialog::onSlotStop()
{
    for(int i=0; i<MAXSIZE; i++)
    {
        workerthread[i]->terminate();
        workerthread[i]->wait();
    }
    startbutton->setEnabled(true);
    stopbutton->setEnabled(false);
}



