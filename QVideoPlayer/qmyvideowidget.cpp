#include "qmyvideowidget.h"

QMyVideoWidget::QMyVideoWidget(QWidget *parent) : QVideoWidget(parent)
{

}

void QMyVideoWidget::setMediaPlayer(QMediaPlayer *player)
{
    // 设置播放器
    mplayer = player;
}

// 键盘按键事件，当用户按下ESC时退出全屏，空格暂停播放
void QMyVideoWidget::keyPressEvent(QKeyEvent *event)
{
    if(!mplayer)
    {
        QVideoWidget::keyPressEvent(event);
        return;
    }

    // ESC
    if((event->key() == Qt::Key_Space) && (isFullScreen()))
    {
        setFullScreen(false);

        event->accept();
        return;
    }

    // 空格
    if((event->key() == Qt::Key_Space))
    {
        if(mplayer->playbackState() == QMediaPlayer::PlayingState) mplayer->pause();
        else mplayer->play();

        event->accept();
        return;
    }
    QVideoWidget::keyPressEvent(event);
}

// 鼠标按键事件，控制视频的暂停和播放
void QMyVideoWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton && mplayer)
    {
        if(mplayer->playbackState() == QMediaPlayer::PlayingState) mplayer->pause();
        else mplayer->play();

        event->accept();
        return;
    }
    QVideoWidget::mousePressEvent(event);
}
