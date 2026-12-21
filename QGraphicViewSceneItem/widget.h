#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QGraphicsView>    // 视图
#include <QGraphicsScene>   // 场景
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QSlider>

#include "pixitem.h"
#include <math.h>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

public:
    void createControlFrameFunc();  // 创建控件框架

private:
    int iAngle; // 角度
    qreal scalevalues;  // 缩放
    qreal tiltvalues;   // 倾斜度

    QGraphicsView *view;  // 视图对象
    QFrame *controlframe; // 控制边框样式
    PixItem *pixitem;

private slots:
    void rotateFunc(int);  // 旋转
    void scaleFunc(int);   // 缩放
    void tiltFunc(int);    // 倾斜

};
#endif // WIDGET_H
