#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QTcpSocket>
#include <QAbstractSocket>
#include <QDataStream>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private slots:
    void on_pushButtonRequest_clicked();

public slots:
    void dispError(QAbstractSocket::SocketError socketerror);
    void opeexic();

private:
    Ui::Dialog *ui;

    QTcpSocket *tcpsocket;
};
#endif // DIALOG_H
