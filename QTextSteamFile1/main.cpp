#include <QCoreApplication>
#include <QFile>
#include <QDebug>
#include <QTextStream>
#include <QDataStream>
#include <QString>

// QTextStream与QDataStream的用法类似，区别在于前者用于读取文本文件，后者用于读取二进制文件
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // 向文件写入数据
    QFile qfs("..\\..\\qtextstreamfile.txt");
    if(!qfs.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "打开文件失败，请重新检查";
    }else
    {
        qDebug() << "打开文件成功";
    }

    QTextStream qwtexts(&qfs);
    qwtexts << (QString)"我要月入过万！！！";
    qfs.close();


    // 读取
    if(!qfs.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "打开文件失败，请重新检查";
    }else
    {
        qDebug() << "打开文件成功";
    }

    QTextStream qrtexts(&qfs);
    while(!qrtexts.atEnd())
    {
        QString strtemp;
        qrtexts >> strtemp;
        qDebug() << strtemp;
    }
    qfs.close();

    return a.exec();
}
