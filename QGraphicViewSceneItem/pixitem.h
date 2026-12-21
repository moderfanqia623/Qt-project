#ifndef PIXITEM_H
#define PIXITEM_H

#include <QGraphicsItem>
#include <QPixmap>
#include <QPainter>

// 图元类，用来显示对应图片
class PixItem : public QGraphicsItem
{
public:
    PixItem(QPixmap *pixmap);

private:
    QPixmap pix;

public:
    QRectF boundingRect() const;

    //  绘图操作，参数说明：1)用于绘图 2)提供图元的风格 3)在哪个widget上绘图
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr);
};

#endif // PIXITEM_H
