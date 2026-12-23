#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QColorDialog>
#include <QPaintEvent>
#include <QPainter>
#include <QTextCharFormat>
// #include <QTextCodec>    // 弃用了
#include <QStringConverter>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QTextCursor>

#include <QUdpSocket>
#include <QTcpSocket>
#include <QTcpServer>
#include <QNetworkInterface>
#include <QHostInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QTimer>
#include <QDateTime>
#include <QListWidget>
#include <QVBoxLayout>
#include <QUuid>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QCloseEvent>
#include <QKeyEvent>
#include <QTextDocumentFragment>
#include <utility>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWidget;
}
QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget() override;

private slots:
    void on_pushButton_FontColor_clicked();

    void on_pushButton_FontUnderLine_clicked(bool checked);

    void on_pushButton_FontItalic_clicked(bool checked);

    void on_pushButton_FontBold_clicked(bool checked);

    void on_comboBox_FontSize_currentTextChanged(const QString &arg1);

    void on_fontComboBox_Font_currentFontChanged(const QFont &f);

    void on_pushButton_ClrearMsg_clicked();

    void on_pushButton_SaveRecord_clicked();

    void on_pushButton_SendMsg_clicked();

    void on_pushButton_Exit_clicked();

    void on_pushButton_SendFile_clicked();

    void onUdpReadyRead();

    void onTcpNewConnection();

private:
    Ui::MainWidget *ui;

    // 声明一个字体颜色成员变量
    QColor FontColor;



    // 在线用户信息结构体
    struct UserInfo
    {
        QString id;         // id唯一
        QString userName;   // 用户名称
        QString hostName;   // 主机名称
        QString ip;         // IP地址
        quint16 tcpPort;    // 该用户监听的TCP文件传输端口
        QDateTime lastSeen; // 最后一次收到心跳的时间
    };

    // 本机信息
    QString m_instanceId;   // 本机唯一id
    QString m_userName;     // 本机用户名
    QString m_hostName;     // 本机主机名
    QString m_localIp;      // 本机局域网IP

    // 在线用户表
    QMap<QString, UserInfo> m_onlineUsers;  // key是实例id

    // 当前在窗口右侧列表中选中的目标用户id 用于发送文件
    QString m_selectedUserId;

    // UDP套接字 广播心跳、聊天、下线消息
    QUdpSocket *m_udpSocket = nullptr;

    // TCP服务器 用于接收其他用户发来的文件
    QTcpServer *m_tcpServer = nullptr;

    // 定时器 定时发送心跳、清理离线用户
    QTimer *m_heartbeatTimer = nullptr;
    QTimer *m_cleanupTimer = nullptr;

    // 窗口右侧三个标签页中的列表控件
    QListWidget *m_listUserName = nullptr;      // 用户名称
    QListWidget *m_listHostName = nullptr;     // 主机名称
    QListWidget *m_listIp = nullptr;            // IP地址

    // 发送端的文件发送状态
    QFile *m_sendFile = nullptr;
    QTcpSocket *m_sendSocket = nullptr;
    qint64 m_sendBytesRemaining = 0;

    // 接收端文件接收状态
    struct RecvState
    {
        QByteArray buffer;          // 数据缓存
        bool headerParsed = false;  // 是否已解析头部
        QString fileName;           // 文件名
        qint64 fileSize = 0;        // 文件总大小
        qint64 receivedSize = 0;    // 已接收大小
        QFile *file = nullptr;      // 写入的文件对象
    };
    QMap<QTcpSocket*, RecvState*> m_recvStates;

    // 初始化本机用户与网络
    void initUserInfo();
    void initNetwork();

    // 获取本机非回环IPv4地址
    QString getLocalIp();

    // 发送UDP广播消息
    void sendUdpBroadcast(const QJsonObject &obj);

    // 发送心跳包
    void sendHeartbeat();

    // 清理超时未心跳的离线用户
    void cleanupOfflineUsers();

    // 刷新右侧在线用户列表与在线人数标签
    void updateUserListUI();

    // 向聊天栏显示聊天消息
    void appendChatMsg(const QString &sender, const QString &time, const QString &htmlContent, bool isSelf);

    // 向聊天栏显示系统提示消息
    void appendSystemMsg(const QString &msg);

    // 分块发送文件数据
    void sendNextFileChunk();

    // 常量UPD广播端口
    static constexpr quint16 UDP_PORT = 8888;

public:
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

};
#endif // MAINWIDGET_H
