/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGroupBox *groupBox;
    QListWidget *listWidget;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton_open;
    QPushButton *pushButton_play;
    QPushButton *pushButton_pause;
    QPushButton *pushButton_stop;
    QPushButton *pushButton_prev;
    QPushButton *pushButton_next;
    QPushButton *pushButton_volumn;
    QSlider *horizontalSlider_volumn;
    QWidget *widget1;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_name;
    QSpacerItem *horizontalSpacer;
    QSlider *horizontalSlider_speed;
    QLabel *label_time;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(691, 580);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/new/prefix1/images/windowicon.png"), QSize(), QIcon::Normal, QIcon::Off);
        MainWindow->setWindowIcon(icon);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(10, 10, 671, 481));
        listWidget = new QListWidget(groupBox);
        listWidget->setObjectName("listWidget");
        listWidget->setGeometry(QRect(10, 20, 651, 451));
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(20, 500, 651, 26));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pushButton_open = new QPushButton(widget);
        pushButton_open->setObjectName("pushButton_open");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/new/prefix1/images/open.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_open->setIcon(icon1);

        horizontalLayout->addWidget(pushButton_open);

        pushButton_play = new QPushButton(widget);
        pushButton_play->setObjectName("pushButton_play");
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/new/prefix1/images/play.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_play->setIcon(icon2);

        horizontalLayout->addWidget(pushButton_play);

        pushButton_pause = new QPushButton(widget);
        pushButton_pause->setObjectName("pushButton_pause");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/new/prefix1/images/pause.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_pause->setIcon(icon3);

        horizontalLayout->addWidget(pushButton_pause);

        pushButton_stop = new QPushButton(widget);
        pushButton_stop->setObjectName("pushButton_stop");
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/new/prefix1/images/stop.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_stop->setIcon(icon4);

        horizontalLayout->addWidget(pushButton_stop);

        pushButton_prev = new QPushButton(widget);
        pushButton_prev->setObjectName("pushButton_prev");
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/new/prefix1/images/previous.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_prev->setIcon(icon5);

        horizontalLayout->addWidget(pushButton_prev);

        pushButton_next = new QPushButton(widget);
        pushButton_next->setObjectName("pushButton_next");
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/new/prefix1/images/next.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_next->setIcon(icon6);

        horizontalLayout->addWidget(pushButton_next);

        pushButton_volumn = new QPushButton(widget);
        pushButton_volumn->setObjectName("pushButton_volumn");
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/new/prefix1/images/Volume.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_volumn->setIcon(icon7);

        horizontalLayout->addWidget(pushButton_volumn);

        horizontalSlider_volumn = new QSlider(widget);
        horizontalSlider_volumn->setObjectName("horizontalSlider_volumn");
        horizontalSlider_volumn->setMaximum(100);
        horizontalSlider_volumn->setValue(20);
        horizontalSlider_volumn->setOrientation(Qt::Horizontal);

        horizontalLayout->addWidget(horizontalSlider_volumn);

        widget1 = new QWidget(centralwidget);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(20, 530, 651, 24));
        horizontalLayout_2 = new QHBoxLayout(widget1);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label_name = new QLabel(widget1);
        label_name->setObjectName("label_name");

        horizontalLayout_2->addWidget(label_name);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        horizontalSlider_speed = new QSlider(widget1);
        horizontalSlider_speed->setObjectName("horizontalSlider_speed");
        horizontalSlider_speed->setMaximum(99);
        horizontalSlider_speed->setOrientation(Qt::Horizontal);

        horizontalLayout_2->addWidget(horizontalSlider_speed);

        label_time = new QLabel(widget1);
        label_time->setObjectName("label_time");

        horizontalLayout_2->addWidget(label_time);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MP3\351\237\263\351\242\221\346\222\255\346\224\276\345\231\250", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "\346\255\214\346\233\262\345\210\227\350\241\250", nullptr));
        pushButton_open->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200", nullptr));
        pushButton_play->setText(QCoreApplication::translate("MainWindow", "\346\222\255\346\224\276", nullptr));
        pushButton_pause->setText(QCoreApplication::translate("MainWindow", "\346\232\202\345\201\234", nullptr));
        pushButton_stop->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242", nullptr));
        pushButton_prev->setText(QCoreApplication::translate("MainWindow", "\344\270\212\344\270\200\346\233\262", nullptr));
        pushButton_next->setText(QCoreApplication::translate("MainWindow", "\344\270\213\344\270\200\346\233\262", nullptr));
        pushButton_volumn->setText(QString());
        label_name->setText(QCoreApplication::translate("MainWindow", "\346\255\214\346\233\262\345\220\215\347\247\260", nullptr));
        label_time->setText(QCoreApplication::translate("MainWindow", "00:00|00:00", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
