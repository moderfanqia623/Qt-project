#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QGridLayout>
#include <QInputDialog>
#include <QMessageBox>

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    QGridLayout *glayout;

    // 学号
    QPushButton *inputstudentnobutton;
    QLineEdit *inputstudentnobuttonLineEdit;

    // 姓名
    QPushButton *inputstudentnamebutton;
    QLineEdit *inputstudentnamebuttonLineEdit;

    // 性别
    QPushButton *inputstudentsexbutton;
    QLineEdit *inputstudentsexbuttonLineEdit;

    // 分数
    QPushButton *inputstudentscorebutton;
    QLineEdit *inputstudentscorebuttonLineEdit;

private slots:
    void modifystudentno();
    void modifystudentname();
    void modifystudentsex();
    void modifystudentscore();

};

#endif // DIALOG_H
