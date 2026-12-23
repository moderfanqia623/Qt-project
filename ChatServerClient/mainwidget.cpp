#include "mainwidget.h"
#include "ui_mainwidget.h"

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);
    setFixedSize(this->width(), this->height());

    // 字体颜色默认初始化为黑色
    FontColor = Qt::black;

    // 设置按钮为可选中状态，否则 clicked(bool checked) 里的 checked 永远是 false
    ui->pushButton_FontBold->setCheckable(true);
    ui->pushButton_FontItalic->setCheckable(true);
    ui->pushButton_FontUnderLine->setCheckable(true);

    // 给输入栏安装事件过滤器，拦截回车键换行
    ui->textEdit_InputMsg->installEventFilter(this);

    // 动态初始化右侧标签页的列表
    auto setupTabList = [](QWidget *tabPage) -> QListWidget* {
        QVBoxLayout *layout = new QVBoxLayout(tabPage); // 垂直布局
        layout->setContentsMargins(2, 2, 2, 2);         // 设置边距
        QListWidget *list = new QListWidget(tabPage);
        layout->addWidget(list);
        return list;
    };
    m_listUserName = setupTabList(ui->tab_userName);
    m_listHostName = setupTabList(ui->tab_hostName);
    m_listIp = setupTabList(ui->tab_ip);

    // 点击任意一个列表项时，记录选中的目标用户，并同步三个列表的选中状态
    auto onUserClicked = [this](QListWidgetItem *item) {
        if(!item) return;
        m_selectedUserId = item->data(Qt::UserRole).toString();

        QListWidget *lists[3] = {m_listUserName, m_listHostName, m_listIp};
        for(auto *lst : lists)
        {
            for(int i = 0; i < lst->count(); ++i)
            {
                QListWidgetItem *it = lst->item(i);
                it->setSelected(it->data(Qt::UserRole).toString() == m_selectedUserId);
            }
        }
    };
    connect(m_listUserName, &QListWidget::itemClicked, this, onUserClicked);
    connect(m_listHostName, &QListWidget::itemClicked, this, onUserClicked);
    connect(m_listIp, &QListWidget::itemClicked, this, onUserClicked);

    // 初始化本机信息和网络
    initUserInfo();
    initNetwork();

    // 初始刷新一次界面 更新显示本机用户和在线人数
    updateUserListUI();
}

MainWidget::~MainWidget()
{
    // 退出时向局域网广播下线消息
    QJsonObject leaveObj;
    leaveObj.insert("type", "leave");
    leaveObj.insert("id", m_instanceId);
    sendUdpBroadcast(leaveObj);

    // 释放发送中的文件与套接字
    if(m_sendSocket)
    {
        m_sendSocket->abort();
        m_sendSocket->deleteLater();
        m_sendSocket = nullptr;
    }
    if(m_sendFile)
    {
        m_sendFile->close();
        delete m_sendFile;
        m_sendFile = nullptr;
    }

    // 释放接收中的文件状态
    for(auto it = m_recvStates.begin(); it != m_recvStates.end(); ++it)
    {
        if(it.value())
        {
            if(it.value()->file)
            {
                if(it.value()->file->isOpen())
                    it.value()->file->close();
                delete it.value()->file;
            }
            delete it.value();
        }
    }
    m_recvStates.clear();

    delete ui;
}

// 初始化本机用户信息
void MainWidget::initUserInfo()
{
    // 生成唯一实例id
    m_instanceId = QUuid::createUuid().toString(QUuid::WithoutBraces);

    // 获取主机名
    m_hostName = QHostInfo::localHostName();

    // 获取系统登录用户名
    QString envUser = qEnvironmentVariable("USERNAME");
    if(envUser.isEmpty())
    {
        // Windows是USERNAME Linux是USER
        envUser = qEnvironmentVariable("USER");
    }
    m_userName = envUser.isEmpty() ? m_hostName : envUser;

    // 获取本机局域网IP
    m_localIp = getLocalIp();
}

// 获取本机局域网IPv4地址
QString MainWidget::getLocalIp()
{
    QString fallbackIp;

    const QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    for(const QNetworkInterface &iface : interfaces)
    {
        // 跳过未启用 未运行 回环接口
        if(!(iface.flags() & QNetworkInterface::IsUp) ||
           !(iface.flags() & QNetworkInterface::IsRunning) ||
            (iface.flags() & QNetworkInterface::IsLoopBack))
            continue;

        const QList<QNetworkAddressEntry> entries = iface.addressEntries();
        for(const QNetworkAddressEntry &entry : entries)
        {
            QHostAddress addr = entry.ip();
            if(addr.protocol() == QAbstractSocket::IPv4Protocol && !addr.isLoopback())
            {
                QString ipStr = addr.toString();

                // 有限选择常见局域网私有网段地址
                if(ipStr.startsWith("192.168.") || ipStr.startsWith("10.") || ipStr.startsWith("172."))
                    return ipStr;

                if(fallbackIp.isEmpty())
                {
                    fallbackIp = ipStr;
                }
            }
        }
    }

    return fallbackIp.isEmpty() ? "127.0.0.1" : fallbackIp;
}

// 初始化网络 -- UDP广播+TCP文件服务
void MainWidget::initNetwork()
{
    // 1.启动TCP服务器 端口设置为0 表示由系统自动分配空闲端口以避免冲突
    m_tcpServer = new QTcpServer(this);
    if(m_tcpServer->listen(QHostAddress::AnyIPv4, 0))
    {
        connect(m_tcpServer, &QTcpServer::newConnection, this, &MainWidget::onTcpNewConnection);
    }
    else
    {
        appendSystemMsg("TCP 文件服务启动失败：" + m_tcpServer->errorString());
    }

    // 2.启动UDP套接字 绑定广播端口
    m_udpSocket = new QUdpSocket(this);
    if(!m_udpSocket->bind(QHostAddress::AnyIPv4, UDP_PORT, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint))
    {
        appendSystemMsg("UDP 端口绑定失败：" + m_udpSocket->errorString());
    }
    connect(m_udpSocket, &QUdpSocket::readyRead, this, &MainWidget::onUdpReadyRead);

    // 3.心跳计时器 每3秒广播一次本机在线状态
    m_heartbeatTimer = new QTimer(this);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &MainWidget::sendHeartbeat);
    m_heartbeatTimer->start(3000);

    // 4.清理定时器 每2秒检查一次是否有超过10秒未心跳的离线用户
    m_cleanupTimer = new QTimer(this);
    connect(m_cleanupTimer, &QTimer::timeout, this, &MainWidget::cleanupOfflineUsers);
    m_cleanupTimer->start(2000);

    // 启动后立刻广播一次心跳
    sendHeartbeat();
}

// 发送UDP广播消息
void MainWidget::sendUdpBroadcast(const QJsonObject &obj)
{
    if(!m_udpSocket) return;
    QByteArray data = QJsonDocument(obj).toJson(QJsonDocument::Compact);

    // 先发一份全局广播
    m_udpSocket->writeDatagram(data, QHostAddress::Broadcast, UDP_PORT);

    // 对每个活跃的网卡的子网广播地址都发一份 防止数据包发不出去或被过滤
    const QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    for(const QNetworkInterface &iface : interfaces)
    {
        if(!(iface.flags() & QNetworkInterface::IsUp) ||
            !(iface.flags() & QNetworkInterface::IsRunning) ||
            (iface.flags() & QNetworkInterface::IsLoopBack))
            continue;

        const QList<QNetworkAddressEntry> entries = iface.addressEntries();
        for(const QNetworkAddressEntry &entry : entries)
        {
            QHostAddress addr = entry.ip();
            if(addr.protocol() != QAbstractSocket::IPv4Protocol || addr.isLoopback())
                continue;

            QHostAddress bcast = entry.broadcast();
            if(!bcast.isNull())
            {
                m_udpSocket->writeDatagram(data, bcast, UDP_PORT);
            }
        }
    }
}

// 发送心跳包
void MainWidget::sendHeartbeat()
{
    QJsonObject obj;
    obj.insert("type", "heartbeat");
    obj.insert("id", m_instanceId);
    obj.insert("user", m_userName);
    obj.insert("host", m_hostName);
    obj.insert("ip", m_localIp);
    obj.insert("port", m_tcpServer ? int(m_tcpServer->serverPort()) : 0);

    sendUdpBroadcast(obj);
}

// 清理超时未心跳的离线用户
void MainWidget::cleanupOfflineUsers()
{
    QDateTime now = QDateTime::currentDateTime();
    bool changed = false;

    for(auto it = m_onlineUsers.begin(); it != m_onlineUsers.end(); )
    {
        // 超过10秒没收到心跳 判定离线
        if(it.value().lastSeen.secsTo(now) > 10)
        {
            if(m_selectedUserId == it.key())
            {
                m_selectedUserId.clear();
            }
            it = m_onlineUsers.erase(it);
            changed = true;
        }
        else
        {
            ++it;
        }
    }

    if(changed)
    {
        updateUserListUI();
    }
}

// 接收UDP广播消息
void MainWidget::onUdpReadyRead()
{
    while(m_udpSocket && m_udpSocket->hasPendingDatagrams())
    {
        QByteArray datagram;
        datagram.resize(int(m_udpSocket->pendingDatagramSize()));
        m_udpSocket->readDatagram(datagram.data(), datagram.size());

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(datagram, &err);
        if(err.error != QJsonParseError::NoError || !doc.isObject())
            continue;

        QJsonObject obj = doc.object();
        QString type = obj.value("type").toString();
        QString id = obj.value("id").toString();

        // 忽略本机自己发出的广播
        if(id == m_instanceId)
            continue;

        if(type == "heartbeat")
        {
            // 收到其他用户的心跳，更新在线列表
            UserInfo info;
            info.id = id;
            info.userName = obj.value("user").toString();
            info.hostName = obj.value("host").toString();
            info.ip = obj.value("ip").toString();
            info.tcpPort = quint16(obj.value("port").toInt());
            info.lastSeen = QDateTime::currentDateTime();

            m_onlineUsers.insert(id, info);
            updateUserListUI();
        }
        else if(type == "leave")
        {
            // 收到用户下线通知
            if(m_onlineUsers.remove(id) > 0)
            {
                if(m_selectedUserId == id)
                {
                    m_selectedUserId.clear();
                }
                updateUserListUI();
            }
        }
        else if(type == "message")
        {
            // 收到其他用户发来的聊天消息
            QString user = obj.value("user").toString();
            QString ip = obj.value("ip").toString();
            QString time = obj.value("time").toString();
            QString html = obj.value("html").toString();

            appendChatMsg(QString("%1 (%2)").arg(user, ip), time, html, false);
        }
    }
}

// 刷新右侧在线用户列表与在线人数标签
void MainWidget::updateUserListUI()
{
    m_listUserName->clear();
    m_listHostName->clear();
    m_listIp->clear();

    auto addUserToList = [&](const QString &id, const QString &user, const QString &host, const QString &ip, bool isSelf)
    {
        QString suffix = isSelf ? "本机" : "";

        auto *item1 = new QListWidgetItem(user + suffix);
        item1->setData(Qt::UserRole, id);
        m_listUserName->addItem(item1);

        auto *item2 = new QListWidgetItem(host + suffix);
        item2->setData(Qt::UserRole, id);
        m_listHostName->addItem(item2);

        auto *item3 = new QListWidgetItem(ip + suffix);
        item3->setData(Qt::UserRole, id);
        m_listIp->addItem(item3);
    };

    // 先添加本机
    addUserToList(m_instanceId, m_userName, m_hostName, m_localIp, true);

    // 再添加局域网其他在线用户
    for(const UserInfo &u : std::as_const(m_onlineUsers))
    {
        addUserToList(u.id, u.userName, u.hostName, u.ip, false);
    }

    // 更新在线人数标签 (本机 + 其他在线用户)
    int totalCount = m_onlineUsers.size() + 1;
    ui->label_CountUser->setText(QString("当前在线用户：%1人").arg(totalCount));
}

// 向聊天栏显示聊天消息
void MainWidget::appendChatMsg(const QString &sender, const QString &time, const QString &htmlContent, bool isSelf)
{
    // // QTextEdit::toHtml()返回的是完整HTML文档  用QTextDocumentFragment提取正文片段
    // QString fragment = QTextDocumentFragment::fromHtml(htmlContent).toHtml();

    // QString prefix;
    // if(isSelf)
    // {
    //     prefix = QString("<b>[我 %1]</b><br>").arg(time);
    // }
    // else
    // {
    //     prefix = QString("<b>[%1 %2]</b><br>").arg(sender.toHtmlEscaped(), time);
    // }

    // ui->textBrowser_PrintMsg->append(prefix + fragment + "<br>");

    QTextBrowser *browser = ui->textBrowser_PrintMsg;
    QTextCursor cursor(browser->document());
    cursor.movePosition(QTextCursor::End);

    // 如果文档已经有内容，换新段落
    if(!browser->document()->isEmpty())
    {
        cursor.insertBlock();
    }

    // 1. 插入发送人与时间前缀（加粗）
    QTextCharFormat prefixFormat;
    prefixFormat.setFontWeight(QFont::Bold);

    QString prefix;
    if(isSelf)
    {
        prefix = QString("[我 %1]").arg(time);
    }
    else
    {
        prefix = QString("[%1 %2]").arg(sender, time);
    }
    cursor.insertText(prefix, prefixFormat);

    // 2. 换行后插入正文片段
    cursor.insertBlock();

    // fromHtml 可以直接解析 QTextEdit::toHtml() 生成的完整 HTML 文档并提取为富文本片段
    QTextDocumentFragment fragment = QTextDocumentFragment::fromHtml(htmlContent);
    cursor.insertFragment(fragment);

    // 3. 滚动到底部
    browser->ensureCursorVisible();
}

// 向聊天栏显示系统提示消息
void MainWidget::appendSystemMsg(const QString &msg)
{
    QString time = QDateTime::currentDateTime().toString("hh:mm:ss");
    ui->textBrowser_PrintMsg->append(QString("<span style='color:gray;'>[系统 %1] %2</span><br>").arg(time, msg.toHtmlEscaped()));
}

// 改变字体颜色
void MainWidget::on_pushButton_FontColor_clicked()
{
    FontColor = QColorDialog::getColor(FontColor, this);
    if(FontColor.isValid())
    {
        ui->textEdit_InputMsg->setTextColor(FontColor); // 设置文本颜色
        ui->textEdit_InputMsg->setFocus();              // 设置光标焦点到该控件
    }
}

// 给文本添加下划线
void MainWidget::on_pushButton_FontUnderLine_clicked(bool checked)
{
    // ui->textEdit_InputMsg->setFontUnderline(checked);   // 设置下划线输入属性
    QTextCharFormat format = ui->textEdit_InputMsg->currentCharFormat(); // 获取光标当前位置的字符格式
    format.setFontUnderline(checked);                // 设置下划线属性 且在输入栏可见
    ui->textEdit_InputMsg->mergeCurrentCharFormat(format); // 将修改后的格式合并到当前光标位置
    ui->textEdit_InputMsg->setFocus();                  // 设置光标焦点到该控件
}

// 设置斜体
void MainWidget::on_pushButton_FontItalic_clicked(bool checked)
{
    // ui->textEdit_InputMsg->setFontItalic(checked);      // 设置下划线输入属性
    // ui->textEdit_InputMsg->setFocus();                  // 设置光标焦点到该控件
    QTextCharFormat format = ui->textEdit_InputMsg->currentCharFormat();
    format.setFontItalic(checked);
    ui->textEdit_InputMsg->mergeCurrentCharFormat(format);
    ui->textEdit_InputMsg->setFocus();
}

// 设置字体加粗
void MainWidget::on_pushButton_FontBold_clicked(bool checked)
{
    // if(checked)
    // {
    //     ui->textEdit_InputMsg->setFontWeight(QFont::Bold);
    // }
    // else
    //     ui->textEdit_InputMsg->setFontWeight(QFont::Normal);

    // ui->textEdit_InputMsg->setFocus();                  // 设置光标焦点到该控件
    QTextCharFormat format = ui->textEdit_InputMsg->currentCharFormat();
    format.setFontWeight(checked ? QFont::Bold : QFont::Normal);
    ui->textEdit_InputMsg->mergeCurrentCharFormat(format);
    ui->textEdit_InputMsg->setFocus();
}

// 设置背景图片
void MainWidget::paintEvent(QPaintEvent *event)
{
    QPainter painters(this);
    painters.drawPixmap(rect(), QPixmap("://your_images"));
}

// 设置字体大小
void MainWidget::on_comboBox_FontSize_currentTextChanged(const QString &arg1)
{
    QTextCharFormat format = ui->textEdit_InputMsg->currentCharFormat();
    format.setFontPointSize(arg1.toDouble());
    ui->textEdit_InputMsg->mergeCurrentCharFormat(format);
    ui->textEdit_InputMsg->setFocus();
}

// 设置字体
void MainWidget::on_fontComboBox_Font_currentFontChanged(const QFont &f)
{
    QTextCharFormat format = ui->textEdit_InputMsg->currentCharFormat();
    format.setFontFamilies(QStringList() << f.family());
    ui->textEdit_InputMsg->mergeCurrentCharFormat(format);
    ui->textEdit_InputMsg->setFocus();
}

// 清除聊天记录
void MainWidget::on_pushButton_ClrearMsg_clicked()
{
    ui->textEdit_InputMsg->clear();
    ui->textBrowser_PrintMsg->clear();
    ui->textEdit_InputMsg->setFocus();
}

// 保存聊天记录
void MainWidget::on_pushButton_SaveRecord_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "保存聊天记录", "", "文本文件 (*.txt);;网页文件 (*.html)");
    if(fileName.isEmpty()) return;

    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "保存失败", "无法写入文件：" + fileName);
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    // 更具扩展名决定保存纯文本还是HTML
    if(fileName.endsWith(".html", Qt::CaseInsensitive) || fileName.endsWith(".htm", Qt::CaseInsensitive))
    {
        out << ui->textBrowser_PrintMsg->toHtml();
    }
    else
    {
        out << ui->textBrowser_PrintMsg->toPlainText();
    }
    file.close();
}

// 发送消息
void MainWidget::on_pushButton_SendMsg_clicked()
{
    // 判断是否有实际本文内容 避免发送空内容
    if(ui->textEdit_InputMsg->toPlainText().trimmed().isEmpty()) return;

    QString html = ui->textEdit_InputMsg->toHtml();
    QString time = QDateTime::currentDateTime().toString("hh:mm:ss");

    // 1.本地聊天窗口显示
    appendChatMsg("我", time, html, true);

    // 2.通过UDP广播给局域网所有在线用户
    QJsonObject obj;
    obj.insert("type", "message");
    obj.insert("id", m_instanceId);
    obj.insert("user", m_userName);
    obj.insert("ip", m_localIp);
    obj.insert("time", time);
    obj.insert("html", html);
    sendUdpBroadcast(obj);

    // 3.清空输入框并保持焦点
    ui->textEdit_InputMsg->clear();
    ui->textEdit_InputMsg->setFocus();
}

// 设置回车为发送 Shift+回车为换行
bool MainWidget::eventFilter(QObject *obj, QEvent *event)
{
    if(obj == ui->textEdit_InputMsg && event->type() == QEvent::KeyPress)
    {
        QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        // 处理普通回车和小键盘回车
        if(keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter)
        {
            // 按shift+enter时不拦截，正常完成换行操作
            if (keyEvent->modifiers() & Qt::ShiftModifier)
            {
                return QWidget::eventFilter(obj, event);
            }

            on_pushButton_SendMsg_clicked();
            return true;
        }
    }

    return QWidget::eventFilter(obj, event);
}

// 重写关闭事件 广播下线
void MainWidget::closeEvent(QCloseEvent *event)
{
    QJsonObject leaveObj;
    leaveObj.insert("type", "leave");
    leaveObj.insert("id", m_instanceId);
    sendUdpBroadcast(leaveObj);

    if(m_sendSocket)
    {
        m_sendSocket->abort();
        m_sendSocket->deleteLater();
        m_sendSocket = nullptr;
    }
    if(m_sendFile)
    {
        m_sendFile->close();
        delete m_sendFile;
        m_sendFile = nullptr;
    }

    QWidget::closeEvent(event);
}

// 退出
void MainWidget::on_pushButton_Exit_clicked()
{
    this->close();
}

// 发送文件 TCP连接目标用户
void MainWidget::on_pushButton_SendFile_clicked()
{
    // 1.检查是否选择了目标用户
    if(m_selectedUserId.isEmpty() || !m_onlineUsers.contains(m_selectedUserId))
    {
        QMessageBox::information(this, "提示", "请在右侧“用户名称 / 主机名称 / IP地址”列表中点击选择一个在线用户作为接收方。");
        return;
    }

    if(m_selectedUserId == m_instanceId)
    {
        QMessageBox::information(this, "提示", "不能给自己发送文件，请选择其他在线用户。");
        return;
    }

    UserInfo target = m_onlineUsers.value(m_selectedUserId);
    if(target.ip.isEmpty() || target.tcpPort == 0)
    {
        QMessageBox::warning(this, "提示", "目标用户的网络信息无效");
        return;
    }

    // 2.选择要发送的文件
    QString filePath = QFileDialog::getOpenFileName(this, "选择要发送的文件");
    if(filePath.isEmpty()) return;

    QFileInfo fi(filePath);
    if(!fi.exists() || !fi.isFile()) return;

    // 3.清理上一次可能残留的发送状态
    if(m_sendSocket)
    {
        m_sendSocket->abort();
        m_sendSocket->deleteLater();
        m_sendSocket = nullptr;
    }

    if(m_sendFile)
    {
        m_sendFile->close();
        delete m_sendFile;
        m_sendFile = nullptr;
    }

    // 4.打开文件
    m_sendFile = new QFile(filePath, this);
    if(!m_sendFile->open(QIODevice::ReadOnly))
    {
        appendSystemMsg("无法打开要发送的文件：" + filePath);
        delete m_sendFile;
        m_sendFile = nullptr;
        return;
    }

    // 5.创建TCP套接字并连接目标用户
    m_sendSocket = new QTcpSocket(this);

    connect(m_sendSocket, &QTcpSocket::connected, this, [this, target, fi]() {
        // 先发送JSON头部 以换行符结尾 包含文件名、大小、发送者
        QJsonObject header;
        header.insert("fileName", fi.fileName());
        header.insert("fileSize", fi.size());
        header.insert("sender", m_userName);

        QByteArray headerBytes = QJsonDocument(header).toJson(QJsonDocument::Compact) + "\n";
        m_sendSocket->write(headerBytes);

        m_sendBytesRemaining = fi.size();
        // 开始分块发送文件内容
        sendNextFileChunk();

        appendSystemMsg(QString("开始向 [%1 (%2)] 发送文件：%3 (%4 字节)").arg(target.userName, target.ip, fi.fileName()).arg(fi.size()));
    });

    connect(m_sendSocket, &QTcpSocket::bytesWritten, this, [this](qint64) {
        if(m_sendBytesRemaining > 0)
        {
            sendNextFileChunk();
        }
        else if(m_sendFile && m_sendFile->atEnd() && m_sendSocket)
        {
            // 文件数据已全部写入系统发送缓冲区 等待发送完毕后断开
            m_sendSocket->disconnectFromHost();
        }
    });

    connect(m_sendSocket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError) {
        if(m_sendSocket)
        {
            appendSystemMsg("文件发送失败：" + m_sendSocket->errorString());
        }
    });

    connect(m_sendSocket, &QTcpSocket::disconnected, this, [this]() {
        if(m_sendSocket)
        {
            appendSystemMsg("文件发送完成。");
            m_sendSocket->deleteLater();
            m_sendSocket = nullptr;
        }
        if(m_sendFile)
        {
            m_sendFile->close();
            delete m_sendFile;
            m_sendFile = nullptr;
        }
        m_sendBytesRemaining = 0;
    });

    m_sendSocket->connectToHost(target.ip, target.tcpPort);
}

// 分块发送文件数据
void MainWidget::sendNextFileChunk()
{
    if(!m_sendSocket || !m_sendFile || !m_sendFile->isOpen()) return;

    const qint64 chunkSize = 64 * 1024; // 每次最多发送64KB
    qint64 toRead = qMin(chunkSize, m_sendBytesRemaining);
    if(toRead <= 0) return;

    QByteArray chunk = m_sendFile->read(toRead);
    if(chunk.isEmpty()) return;

    m_sendSocket->write(chunk);
    m_sendBytesRemaining -= chunk.size();
}

// 接收TCP文件连接
void MainWidget::onTcpNewConnection()
{
    while(m_tcpServer && m_tcpServer->hasPendingConnections())
    {
        QTcpSocket *socket = m_tcpServer->nextPendingConnection();

        RecvState *state = new RecvState;
        state->file = new QFile(this);
        m_recvStates.insert(socket, state);

        connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
            RecvState *st = m_recvStates.value(socket);
            if(!st) return;

            st->buffer.append(socket->readAll());

            // 1.如果还没解析头部 先按换行符拆分JSON头部
            if(!st->headerParsed)
            {
                int idx = st->buffer.indexOf('\n');
                if(idx == -1) return;

                QByteArray headerData = st->buffer.left(idx);
                st->buffer.remove(0, idx + 1);

                QJsonParseError err;
                QJsonDocument doc = QJsonDocument::fromJson(headerData, &err);
                if(err.error != QJsonParseError::NoError || !doc.isObject())
                {
                    appendSystemMsg("收到无效的文件头，传输终止。");
                    socket->disconnectFromHost();
                    return;
                }

                QJsonObject obj = doc.object();
                st->fileName = obj.value("fileName").toString();
                st->fileSize = obj.value("fileSize").toVariant().toLongLong();
                QString sender = obj.value("sender").toString();

                // 默认保存到程序运行目录下的received_files文件夹
                QString saveDir = QDir::currentPath() + "/received_files";
                QDir().mkpath(saveDir);

                // 如果重名 自动加序号避免覆盖
                QString baseName = QFileInfo(st->fileName).completeBaseName();
                QString suffix = QFileInfo(st->fileName).suffix();
                QString savePath = saveDir + "/" + st->fileName;
                int count = 1;
                while(QFile::exists(savePath))
                {
                    savePath = QString("%1/%2_%3.%4").arg(saveDir, baseName).arg(count++).arg(suffix);
                }

                st->file->setFileName(savePath);
                if(!st->file->open(QIODevice::WriteOnly))
                {
                    appendSystemMsg("无法创建接收文件：" + savePath);
                    socket->disconnectFromHost();
                    return;
                }

                st->headerParsed = true;
                appendSystemMsg(QString("正在接收来自 [%1] 的文件：%2 (%3 字节)...").arg(sender, st->fileName).arg(st->fileSize));
            }

            // 2.写入已收到的文件数据
            if(st->headerParsed && !st->buffer.isEmpty())
            {
                qint64 written = st->file->write(st->buffer);
                st->receivedSize += written;
                st->buffer.clear();
            }

            // 3.怕段是否接收完成
            if(st->headerParsed && st->receivedSize >= st->fileSize)
            {
                st->file->close();
                appendSystemMsg(QString("文件接收完成：%1 (保存至 %2) ").arg(st->fileName, st->file->fileName()));
                socket->disconnectFromHost();
            }
        });

        connect(socket, &QTcpSocket::disconnected, this, [this, socket]() {
            RecvState *st = m_recvStates.take(socket);
            if(st)
            {
                if(st->file)
                {
                    if(st->file->isOpen())
                        st->file->close();
                    delete st->file;
                }
                delete st;
            }
            socket->deleteLater();
        });
    }
}
