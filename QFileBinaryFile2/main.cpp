#include <QCoreApplication>
#include <QFile>
#include <QDebug>
#include <QDir>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // 将qnumber的数据写入到文件
    qint32 qnumber[3] = {1,2,3};

    // 将qnumber的数据以二进制方式存储到字节数组当中
    QByteArray wbytearray;
    wbytearray.resize(sizeof(qnumber));
    for(int i=0; i<3; i++)
    {
        // 将每个整数复制到字符数组里面去
        memcpy(wbytearray.data()+i*sizeof(qint32), &(qnumber[i]), sizeof(qint32));
    }

    qDebug() << "当前工作目录：" << QDir::currentPath();

    // 将bytearray字节数组存储至对应文件当中QFileBinaryByte.txt
    QFile qfs("..\\..\\QFileBinaryByte.dat");
    if(!qfs.open(QIODevice::WriteOnly))
    {
        qDebug() << "打开文件失败，请重新检查";
    }else
    {
        qDebug() << "文件打开成功";
    }

    qfs.write(wbytearray);
    qfs.close();


    // 读二进制文件
    if(!qfs.open(QIODevice::ReadOnly))
    {
        qDebug() << "打开文件失败，请重新检查";
    }else
    {
        qDebug() << "文件打开成功";
    }
    // 输出读取的二进制数据
    QByteArray rbytearray = qfs.readAll();
    qDebug() << "bytearray: " << rbytearray;

    // 将二进制数据转化为整数
    char *ctemp = rbytearray.data();
    while(*ctemp)
    {
        qDebug() << *(qint32*)ctemp;
        ctemp = ctemp + sizeof(qint32);
    }
    qfs.close();

    return a.exec();
}
