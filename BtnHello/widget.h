#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QHBoxLayout>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

// 槽函数
private slots:
    void showText(); // 当点击按钮时执行的函数

private:
    QPushButton *btn;
    QLineEdit *edit;
    bool isShow;    // 判断文字是否已显示

};
#endif // WIDGET_H
