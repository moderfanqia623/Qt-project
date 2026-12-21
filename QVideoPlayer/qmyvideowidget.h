#ifndef QMYVIDEOWIDGET_H
#define QMYVIDEOWIDGET_H

#include <QtMultimediaWidgets/QVideoWidget>
#include <QtMultimedia/QMediaPlayer>
#include <QWidget>
#include <QObject>
#include <QKeyEvent>
#include <QMouseEvent>

class QMyVideoWidget : public QVideoWidget
{
public:
    QMyVideoWidget(QWidget *parent=Q_NULLPTR);

    void setMediaPlayer(QMediaPlayer *player);

private:
    QMediaPlayer *mplayer;

protected:
    void keyPressEvent(QKeyEvent *event);
    void mousePressEvent(QMouseEvent *event);
};

#endif // QMYVIDEOWIDGET_H
