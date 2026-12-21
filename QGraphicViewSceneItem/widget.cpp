#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("GraphicsView图像视图框架应用程序测试");
    // 初始化旋转、缩放、倾斜值
    iAngle = 0;
    scalevalues = 2;
    tiltvalues = 2;

    // 场景
    QGraphicsScene *scene = new QGraphicsScene;
    scene->setSceneRect(-200,-200,380,380);
    // 将图片放到图元中
    QPixmap *pixmap = new QPixmap("E:\\Code\\Qt\\QGraphicViewSceneItem\\neco.jpeg");
    pixitem = new PixItem(pixmap);
    // 将图元添加到场景
    scene->addItem(pixitem);
    // 视图 -- 添加场景
    view = new QGraphicsView;
    view->setScene(scene);
    view->setMinimumSize(800, 600);

    controlframe = new QFrame;
    createControlFrameFunc();

    // 主窗体布局设计 -- 子布局
    QHBoxLayout *hlayout = new QHBoxLayout;
    hlayout->addWidget(view);
    hlayout->addWidget(controlframe);

    setLayout(hlayout); // 向布局中添加子布局
}

Widget::~Widget() {}

void Widget::rotateFunc(int val)  // 旋转
{
    view->rotate(val-iAngle);
    iAngle = val;
}

void Widget::scaleFunc(int val)   // 缩放
{
    qreal qs;
    if(val>scalevalues)
        qs = pow(1.1, (val-scalevalues));
    else
        qs = pow(1/1.1, (scalevalues-val));
    view->scale(qs, qs);
    scalevalues = val;
}

void Widget::tiltFunc(int val)    // 倾斜
{
    view->shear((val-tiltvalues)/2.0, 0);
    tiltvalues = val;
}

void Widget::createControlFrameFunc()  // 创建控件框架
{
    // 旋转
    QSlider *rotateslider = new QSlider;
    rotateslider->setOrientation(Qt::Horizontal);
    rotateslider->setRange(0,360);

    QHBoxLayout *rotatelayout = new QHBoxLayout;
    rotatelayout->addWidget(rotateslider);

    QGroupBox *rotategroup = new QGroupBox("图形旋转");
    rotategroup->setLayout(rotatelayout);

    // 缩放
    QSlider *scaleslider = new QSlider;
    scaleslider->setOrientation(Qt::Horizontal);
    scaleslider->setRange(0,2*scalevalues);
    scaleslider->setValue(scalevalues);     // 设置滑块初始值为scalevalues

    QHBoxLayout *scalelayout = new QHBoxLayout;
    scalelayout->addWidget(scaleslider);

    QGroupBox *scalegroup = new QGroupBox("图形缩放");
    scalegroup->setLayout(scalelayout);

    // 倾斜
    QSlider *tiltslider = new QSlider;
    tiltslider->setOrientation(Qt::Horizontal);
    tiltslider->setRange(0,2*tiltvalues);
    tiltslider->setValue(tiltvalues);

    QHBoxLayout *tiltlayout = new QHBoxLayout;
    tiltlayout->addWidget(tiltslider);

    QGroupBox *tiltgroup = new QGroupBox("图形倾斜");
    tiltgroup->setLayout(tiltlayout);

    // 连接信号槽
    connect(rotateslider, &QSlider::valueChanged, this, &Widget::rotateFunc);
    connect(scaleslider, &QSlider::valueChanged, this, &Widget::scaleFunc);
    connect(tiltslider, &QSlider::valueChanged, this, &Widget::tiltFunc);

    // 设计布局
    QVBoxLayout *vlayoutframe = new QVBoxLayout;
    vlayoutframe->addWidget(rotategroup);
    vlayoutframe->addWidget(scalegroup);
    vlayoutframe->addWidget(tiltgroup);

    controlframe->setLayout(vlayoutframe);
}
