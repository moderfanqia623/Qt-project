#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>
#include <QFileDialog>
#include <QList>
#include <QUrl>
#include <QListWidgetItem>
#include <QDir>
#include <QCoreApplication>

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

    // 自定义播放模式
    enum PlayMode
    {
        Sequential, // 顺序播放
        LoopAll,    // 列表循环
        SingleLoop  // 单曲循环
    };

private:
    Ui::MainWindow *ui;

    QMediaPlayer *player;
    QAudioOutput *audioOutput;  // 音频输出对象
    QList<QUrl> playlist;       // 歌曲列表
    int curIndex;               // 当前播放下标
    PlayMode playMode;          // 播放模式

    QString drtTime;    // 歌曲总时长
    QString pstTime;    // 当前播放位置

    bool ismute;        // 是否静音
    qint64 lastVolumn;  // 保存音量

    void playByIndex(int idx);  // 按下表播放歌曲，刷新UI列表选中行

private slots:
    void onStateChange(QMediaPlayer::PlaybackState state);  // 播放状态切换
    void onPlaylistChange(int pos);                    // 歌曲切换时更换新显示的歌曲名称
    void onDrtChange(qint64 drt);                      // 歌曲切换时更新歌曲的总时长
    void onPstChange(qint64 pos);                      // 当前播放进度更新
    void onMediaEnd(QMediaPlayer::MediaStatus status); // 播放结束自动切歌

    void on_pushButton_open_clicked();
    void on_pushButton_play_clicked();
    void on_pushButton_pause_clicked();
    void on_pushButton_stop_clicked();
    void on_pushButton_prev_clicked();
    void on_pushButton_next_clicked();
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
    void on_pushButton_volumn_clicked();
};
#endif // MAINWINDOW_H
