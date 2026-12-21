#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>    // 复选框
#include <QFileDialog>  // 文件对话框
#include <QDateTime>
#include <QHBoxLayout>
#include <QVBoxLayout>

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    // 文件路径名称
    QLabel *labelfilename;
    QLineEdit *lineeditfilename;
    QPushButton *buttongetfilename;

    // 文件大小
    QLabel *labelfilesize;
    QLineEdit *lineeditfilesize;

    // 文件创建时间
    QLabel *labelfilecreatetime;
    QLineEdit *lineeditfilecreatetime;

    // 文件最后修改时间
    QLabel *labelfilemodifytime;
    QLineEdit *lineeditfilemodifytime;

    // 文件最后访问时间
    QLabel *labelfileaccesstime;
    QLineEdit *lineeditfileaccesstime;

    // 文件属性以及对应复选按钮
    QLabel *labelfileattribute;
    QCheckBox *checkboxisfile;
    QCheckBox *checkboxishide;
    QCheckBox *checkboxisreadable;
    QCheckBox *checkboxiswritable;
    QCheckBox *checkboxisexecute;
    QPushButton *buttongetfileinfo;

private slots:
    void getFileNamePathAndName();
    void getFileAttibuteInfo();

};
#endif // DIALOG_H
