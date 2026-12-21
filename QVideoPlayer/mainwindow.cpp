#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , lastVolumn(0)
{
    ui->setupUi(this);

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setVideoOutput(ui->graphicsView);
    ui->graphicsView->setMediaPlayer(player);

    connect(player, &QMediaPlayer::playbackStateChanged, this, &MainWindow::onStateButtonChanged);
    connect(player, &QMediaPlayer::positionChanged, this, &MainWindow::onPosTimeChanged);
    connect(player, &QMediaPlayer::durationChanged, this, &MainWindow::onDrtTimeChanged);
    connect(ui->horizontalSlider_pos, &QSlider::sliderMoved, this, &MainWindow::onSliderJump);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onStateButtonChanged(QMediaPlayer::PlaybackState state)
{
    ui->pushButton_play->setEnabled(!(state == QMediaPlayer::PlayingState));
    ui->pushButton_pause->setEnabled(state == QMediaPlayer::PlayingState);
    ui->pushButton_stop->setEnabled(state == QMediaPlayer::PlayingState);
}

void MainWindow::onDrtTimeChanged(qint64 drt)  // 更新视频文件总时长
{
    ui->horizontalSlider_pos->setMaximum(drt);

    int sec = drt/1000;
    int min = sec/60;
    sec = sec%60;
    drtTime = QString("%1:%2").arg(min, 2, 10, QChar('0')).arg(sec, 2, 10, QChar('0'));
    ui->label_time->setText(posTime + "|" + drtTime);
}

void MainWindow::onPosTimeChanged(qint64 pos)  // 更新视频当前播放时间
{
    if(ui->horizontalSlider_pos->isSliderDown())
    {
        return; // 如果正在手动拖动滑块，则直接返回
    }

    ui->horizontalSlider_pos->setSliderPosition(pos);

    int sec = pos/1000;
    int min = sec/60;
    sec = sec%60;
    posTime = QString("%1:%2").arg(min, 2, 10, QChar('0')).arg(sec, 2, 10, QChar('0'));
    ui->label_time->setText(posTime + "|" + drtTime);
}

void MainWindow::onSliderJump(qint64 val)      // 拖动进度条跳转
{
    player->setPosition(val);
}

void MainWindow::on_pushButton_open_clicked()
{
    QString curPath = QDir::homePath();
    QString title = "请选择视频文件";
    QString filter = "所有文件(*.*);;mp4文件(*.mp4)";
    QString strfile = QFileDialog::getOpenFileName(this, title, curPath, filter);

    if(strfile.isEmpty()) return;

    QFileInfo fileinfo(strfile);
    ui->label_name->setText(fileinfo.fileName());
    player->setSource(QUrl::fromLocalFile(strfile));
    player->play();
}


void MainWindow::on_pushButton_play_clicked()
{
    if(player->source().isEmpty()) return;
    player->play();
}


void MainWindow::on_pushButton_pause_clicked()
{
    player->pause();
}


void MainWindow::on_pushButton_stop_clicked()
{
    player->stop();
    ui->horizontalSlider_pos->setSliderPosition(0);
    posTime = "00:00";
    // drtTime = "00:00"; // 如果还没打开视频就点击stop按钮，onDrtTimeChanged槽函数就不会被触发，即drtTime不会被初始化，此时时长显示就会出错
    // “停止”兜底判断
    if (drtTime.isEmpty()) drtTime = "00:00";
    ui->label_time->setText(posTime + "|" + drtTime);

    // qDebug() << "stop: " << posTime << "|" << drtTime;
}


void MainWindow::on_pushButton_volumn_clicked()
{
    static bool mute = false;
    if(!mute)
    {
        mute = true;
        lastVolumn = ui->horizontalSlider_volumn->value();
        audioOutput->setVolume(0);
        ui->pushButton_volumn->setIcon(QIcon(":new/prefix1/images/mute.png"));
        ui->horizontalSlider_volumn->setValue(0);
    } else
    {
        mute = false;
        audioOutput->setVolume(lastVolumn);
        ui->pushButton_volumn->setIcon(QIcon(":new/prefix1/images/Volume.png"));
        ui->horizontalSlider_volumn->setValue(lastVolumn);
    }
}

