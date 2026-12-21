#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qmyvideowidget.h"
#include <QMainWindow>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>
#include <QtMultimediaWidgets/QVideoWidget>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QMediaPlayer *player;       // 视频画面输出
    QAudioOutput *audioOutput;  // 视频音频输出
    QString drtTime;    // 视频文件总时间
    QString posTime;    // 视频播放当前位置

    qint64 lastVolumn;

private slots:
    void onStateButtonChanged(QMediaPlayer::PlaybackState state);
    void onDrtTimeChanged(qint64 drt);  // 更新视频文件总时长
    void onPosTimeChanged(qint64 pos);  // 更新视频当前播放时间
    void onSliderJump(qint64 val);      // 拖动进度条跳转
    void on_pushButton_open_clicked();
    void on_pushButton_play_clicked();
    void on_pushButton_pause_clicked();
    void on_pushButton_stop_clicked();
    void on_pushButton_volumn_clicked();
};
#endif // MAINWINDOW_H
