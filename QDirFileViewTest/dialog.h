#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QApplication>
#include <QListWidget>
#include <QListWidgetItem>
#include <QLineEdit>
#include <QDir>
#include <QFileInfoList>
#include <QVBoxLayout>
#include <QStringList>

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    QLineEdit *filelineedit;        // 显示所选择目录名称
    QListWidget *filelistwidget;    // 列表框：展示目录和文件
    QVBoxLayout *glayout;

public:
    void showFileInfoList(QFileInfoList list);  // 显示目录和文件所对应的图标

public slots:
    void showDir();
    void showDir(QDir dir);
    void dispDir(QListWidgetItem *item);
};
#endif // DIALOG_H
