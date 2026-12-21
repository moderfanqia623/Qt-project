#include "drawwidget.h"
#include <QFileDialog>
#include <QMessageBox>

DrawWidget::DrawWidget(QWidget *parent)
    : QWidget{parent}
{
    setAutoFillBackground(true);
    setPalette(QPalette(Qt::white));
    pix = new QPixmap(size());
    pix->fill(Qt::white);

    // 设置绘制区窗口最小尺寸
    setMinimumSize(600, 400);

    // 把初始画布入栈，作为历史起点
    isDrawing = false;
    stack.push(new QPixmap(*pix));
}

DrawWidget::~DrawWidget()
{
    delete pix;
    // 清空历史栈
    while (!stack.isEmpty())
    {
        delete stack.pop();
    }
}

void DrawWidget::setStyle(int s)
{
    style = s;
}

void DrawWidget::setWidth(int w)
{
    customwidth = w;
}

void DrawWidget::setColor(QColor c)
{
    color = c;
}

void DrawWidget::clearFunc()
{
    stack.push(new QPixmap(*pix));
    delete pix;

    QPixmap *cPix = new QPixmap(size());
    cPix->fill(Qt::white);
    pix = cPix;
    update();
}

void DrawWidget::saveImage()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("保存绘图"), "", tr("PNG 图片 (*.png)"));

    if(filePath.isEmpty())
        return;

    bool ok = pix->save(filePath, "PNG");
    if(ok)
    {
        QMessageBox::information(this, tr("提示"), tr("图片保存成功"));
    } else
    {
        QMessageBox::warning(this, tr("警告"), tr("图片保存失败"));
    }
}

void DrawWidget::undoFunc()
{
    if(stack.size() <= 1)
        return;

    QPixmap *lastPix = stack.pop();
    delete pix;
    pix = lastPix;

    update();
}

void DrawWidget::mousePressEvent(QMouseEvent *e)
{
    startpos = e->pos();
    isDrawing = true;
    // 仅在按下鼠标时保存当前画布到栈
    stack.push(new QPixmap(*pix));
}

void DrawWidget::mouseReleaseEvent(QMouseEvent *e)
{
    isDrawing = false;
}

void DrawWidget::mouseMoveEvent(QMouseEvent *e)
{
    if(!isDrawing) return;  // 鼠标未按下时不绘图

    QPainter *painter = new QPainter;
    QPen pen;
    pen.setStyle((Qt::PenStyle)style);
    pen.setWidth(customwidth);
    pen.setColor(color);

    painter->begin(pix);    // 绑定画笔到pix这块画布
    painter->setPen(pen);   // 给当前画笔赋值样式
    painter->drawLine(startpos, e->pos());
    painter->end();         // 结束绘图

    startpos = e->pos();
    update();
}

void DrawWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.drawPixmap(QPoint(0,0), *pix);
}

void DrawWidget::resizeEvent(QResizeEvent *event)
{
    if(height()>pix->height() || width()>pix->width())
    {
        QPixmap *newPix = new QPixmap(size());
        newPix->fill(Qt::white);
        QPainter ps(newPix);
        ps.drawPixmap(QPoint(0,0), *pix);
        delete pix;
        pix = newPix;
    }

    QWidget::resizeEvent(event);
}
