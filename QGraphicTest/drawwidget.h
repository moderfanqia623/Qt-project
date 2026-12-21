#ifndef DRAWWIDGET_H
#define DRAWWIDGET_H

#include <QWidget>
#include <QtGui>
#include <QMouseEvent>  // 鼠标事件
#include <QPaintEvent>  // 绘制事件
#include <QResizeEvent> // 实时获取窗口操作等大小
#include <QColor>
#include <QPixmap>      // 显示图像
#include <QPainter>
#include <QPalette>
#include <QPen>
#include <QStack>

class DrawWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DrawWidget(QWidget *parent = nullptr);
    ~DrawWidget();

    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);

public slots:
    void setStyle(int); // 设置线风格
    void setWidth(int); // 设置线宽度
    void setColor(QColor); // 设置线颜色
    void clearFunc();   // 清除函数
    void saveImage();   // 保存绘图为图片
    void undoFunc();    // 撤销

private:
    QPixmap *pix;    // 屏幕上显示图像
    QPoint startpos; // 起笔坐标
    QPoint endpos;   // 落笔坐标
    int style, customwidth; // 线风格和宽度
    QColor color;    // 线颜色

    QStack<QPixmap *> stack;    // 用栈来保存历史画布
    bool isDrawing;     // 只在一次绘制完成后保存画布
};

#endif // DRAWWIDGET_H
