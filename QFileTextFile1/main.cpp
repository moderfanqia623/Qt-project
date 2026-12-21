#include <QCoreApplication>
#include <QFile>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // 创建QFile对象，指定操作的相关文件
    QFile qfs("E:\\Code\\Qt\\QFileTextFile1\\file1.txt");   // 没有此文件会自动创建

    // 打开文件进行读写操作
    if(!qfs.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "打开文件失败，请重新检查";
    }else
    {
        qDebug() << "文件打开成功";
    }

    // 向打开的文件写入信息
    qfs.write("为我花生\n");
    qfs.write("我在学Qt\n");
    qfs.write("已经学完一半了！\n");
    qfs.write("再加把劲!!");

    // 关闭文件
    qfs.close();




    // 读取文件数据
    if(!qfs.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "打开文件失败，请重新检查";
    }else
    {
        qDebug() << "文件打开成功";
    }

    // 定义字符指针
    char *pStr = new char[200];
    qint64 rcount = qfs.readLine(pStr, 200);
    while((rcount != 0) && (rcount != -1))
    {
        qDebug() << pStr;
        rcount = qfs.readLine(pStr, 200);
    }

    // 关闭文件
    qfs.close();

    return a.exec();
}
