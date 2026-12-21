#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileInfo>

// bool ismute = false;    // 是否静音
// qint64 lastVolumn = 0;  // 保存音量

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , curIndex(0)
    , playMode(LoopAll)
    , ismute(false)
    , lastVolumn(0)
{
    ui->setupUi(this);
    setFixedSize(691, 580); // 固定窗口大小
    QString curpath = QCoreApplication::applicationDirPath();
    qDebug() << curpath;

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);


    connect(player, &QMediaPlayer::playbackStateChanged, this, &MainWindow::onStateChange);
    connect(player, &QMediaPlayer::positionChanged, this, &MainWindow::onPstChange);
    connect(player, &QMediaPlayer::durationChanged, this, &MainWindow::onDrtChange);
    connect(player, &QMediaPlayer::mediaStatusChanged, this, &MainWindow::onMediaEnd);
    connect(ui->horizontalSlider_speed, &QSlider::sliderMoved, this, [this](int val){
        player->setPosition(val);
    });     // 拖动滑块改变播放进度
    connect(ui->horizontalSlider_volumn, &QSlider::valueChanged, this, [this](int vol){
        audioOutput->setVolume(vol / 100.0);
        if(!ismute) lastVolumn = vol;   // 非静音状态实时更新保存音量
    });     // 拖动滑块改变播放音量
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::playByIndex(int idx)
{
    if(playlist.isEmpty()) return;
    if(idx < 0 || idx >= playlist.size()) return;

    curIndex = idx;
    player->setSource(playlist[curIndex]);
    player->play();

    ui->listWidget->setCurrentRow(curIndex);
    onPlaylistChange(curIndex);
}

void MainWindow::onStateChange(QMediaPlayer::PlaybackState state)
{
    ui->pushButton_play->setEnabled(!(state == QMediaPlayer::PlayingState));
    ui->pushButton_pause->setEnabled(state == QMediaPlayer::PlayingState);
    ui->pushButton_stop->setEnabled(state == QMediaPlayer::PlayingState);
}

void MainWindow::onPlaylistChange(int pos)
{
    ui->listWidget->setCurrentRow(pos);
    QListWidgetItem *item = ui->listWidget->currentItem();
    if(item) ui->label_name->setText(item->text());
}

void MainWindow::onDrtChange(qint64 drt)
{
    // 拿到歌曲的总时长（毫秒）后，重新设置滑块的最大值
    ui->horizontalSlider_speed->setMaximum(drt);

    int sec = drt/1000; // 秒
    int min = sec/60;   // 分
    sec = sec%60;       // 得到x分x秒中的秒数

    // drtTime = QString::asprintf("%d:%d", min, sec);
    drtTime = QString("%1:%2").arg(min, 2, 10, QChar('0')).arg(sec, 2, 10, QChar('0'));
    ui->label_time->setText(pstTime + "|" + drtTime);
}

void MainWindow::onPstChange(qint64 pos)
{
    if(ui->horizontalSlider_speed->isSliderDown()) return;

    ui->horizontalSlider_speed->setSliderPosition(pos);
    int curSec = pos/1000;
    int min = curSec/60;
    int sec = curSec%60;

    // drtTime = QString::asprintf("%d:%d", min, sec);
    pstTime = QString("%1:%2").arg(min, 2, 10, QChar('0')).arg(sec, 2, 10, QChar('0'));
    ui->label_time->setText(pstTime + "|" + drtTime);
}

void MainWindow::onMediaEnd(QMediaPlayer::MediaStatus status)
{
    if(status != QMediaPlayer::EndOfMedia) return;

    if(playMode == SingleLoop)
    {
        playByIndex(curIndex);
    } else if(playMode == LoopAll)
    {
        curIndex++;
        if(curIndex >= playlist.size()) curIndex = 0;
        playByIndex(curIndex);
    }
    // Sequential顺序播放播完停止，所以这里不做处理
}

void MainWindow::on_pushButton_open_clicked()
{
    // 添加歌曲文件
    QString currenPath = QDir::homePath();
    QString dlgTitle = "请选择音频文件:";  // 文件对话框标题
    QString strFilter = "所有文件(*.*);;音频文件(*.mp3 *.wav);;mp3文件(*.mp3);;wav文件(*.wav)";
    QStringList fileList = QFileDialog::getOpenFileNames(this, dlgTitle, currenPath, strFilter);

    if(fileList.count() < 1) return;

    for(int i=0; i<fileList.count(); i++)
    {
        QString afile = fileList.at(i);
        playlist.append(QUrl::fromLocalFile(afile));  // 添加文件

        QFileInfo fileinfo(afile);
        ui->listWidget->addItem(fileinfo.fileName());
    }

    // 当前无播放，则自动播放第一首
    if(player->playbackState() != QMediaPlayer::PlayingState)
    {
        playByIndex(0);
    }
}

void MainWindow::on_pushButton_play_clicked()
{
    if(playlist.isEmpty()) return;
    player->play();
}

void MainWindow::on_pushButton_pause_clicked()
{
    player->pause();
}

void MainWindow::on_pushButton_stop_clicked()
{
    player->stop();
    ui->horizontalSlider_speed->setSliderPosition(0);
    pstTime = "00:00";
    ui->label_time->setText(pstTime + "|" + drtTime);
}

void MainWindow::on_pushButton_prev_clicked()
{
    if(playlist.isEmpty()) return;
    curIndex--;
    if(curIndex < 0)
    {
        curIndex = playlist.size() - 1;
    }
    playByIndex(curIndex);
}

void MainWindow::on_pushButton_next_clicked()
{
    if(playlist.isEmpty()) return;
    curIndex++;
    if(curIndex >= playlist.size())
    {
        curIndex = 0;
    }
    playByIndex(curIndex);
}


void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    int row = ui->listWidget->row(item);
    playByIndex(row);
}


void MainWindow::on_pushButton_volumn_clicked()
{
    if(!ismute)
    {
        ismute = true;
        lastVolumn = ui->horizontalSlider_volumn->value();   // 存储静音前滑块的音量，方便后续恢复
        audioOutput->setVolume(0);
        ui->horizontalSlider_volumn->setValue(0);
        ui->pushButton_volumn->setIcon(QIcon(":new/prefix1/images/mute.png"));
    } else {
        ismute = false;
        audioOutput->setVolume(lastVolumn);
        ui->horizontalSlider_volumn->setValue(lastVolumn);
        ui->pushButton_volumn->setIcon(QIcon(":new/prefix1/images/Volume.png"));
    }
}

