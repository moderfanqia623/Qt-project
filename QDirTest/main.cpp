#include <QCoreApplication>
#include <QDir>
#include <QStringList>
#include <QtDebug>

// 获取目录下文件大小
qint64 getDirFileInfoSizeFunc(const QString &qpath)
{
    QDir qdirs(qpath);
    qint64 qsize = 0;

    foreach(QFileInfo finfo, qdirs.entryInfoList(QDir::Files))
    {
        qsize += finfo.size();
    }
    foreach(QString sDir, qdirs.entryList(QDir::Dirs|QDir::NoDotAndDotDot))
    {
        qsize += getDirFileInfoSizeFunc(qpath+QDir::separator()+sDir);
    }

    char uint = 'B';

    qint64 curdirsize = qsize;

    if(curdirsize > 1024)
    {
        curdirsize = curdirsize / 1024;
        uint = 'K';

        if(curdirsize>1024)
        {
            curdirsize = curdirsize / 1024;
            uint = 'M';

            if(curdirsize>1024)
            {
                curdirsize = curdirsize / 1024;
                uint = 'G';

                if(curdirsize>1024)
                {
                    curdirsize = curdirsize / 1024;
                    uint = 'T';
                }
            }
        }
    }

    qDebug() << "目录占据空间为：" << curdirsize << uint << "\t" << qPrintable(qpath);

    return qsize;
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QString strPath;
    strPath = QDir::currentPath();  // 获取当前目录
    qDebug() << "当前目录为：" << strPath;

    getDirFileInfoSizeFunc(strPath);

    return a.exec();
}
