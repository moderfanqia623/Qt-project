/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "qmyvideowidget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QMyVideoWidget *graphicsView;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pushButton_open;
    QPushButton *pushButton_play;
    QPushButton *pushButton_pause;
    QPushButton *pushButton_stop;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButton_volumn;
    QSlider *horizontalSlider_volumn;
    QHBoxLayout *horizontalLayout;
    QLabel *label_name;
    QSpacerItem *horizontalSpacer;
    QSlider *horizontalSlider_pos;
    QLabel *label_time;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(680, 541);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/new/prefix1/images/windowicon.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        MainWindow->setWindowIcon(icon);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        graphicsView = new QMyVideoWidget(centralwidget);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(10, 10, 661, 411));
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(10, 430, 661, 58));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        pushButton_open = new QPushButton(widget);
        pushButton_open->setObjectName("pushButton_open");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/new/prefix1/images/open.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_open->setIcon(icon1);

        horizontalLayout_2->addWidget(pushButton_open);

        pushButton_play = new QPushButton(widget);
        pushButton_play->setObjectName("pushButton_play");
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/new/prefix1/images/play.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_play->setIcon(icon2);

        horizontalLayout_2->addWidget(pushButton_play);

        pushButton_pause = new QPushButton(widget);
        pushButton_pause->setObjectName("pushButton_pause");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/new/prefix1/images/pause.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_pause->setIcon(icon3);

        horizontalLayout_2->addWidget(pushButton_pause);

        pushButton_stop = new QPushButton(widget);
        pushButton_stop->setObjectName("pushButton_stop");
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/new/prefix1/images/stop.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_stop->setIcon(icon4);

        horizontalLayout_2->addWidget(pushButton_stop);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        pushButton_volumn = new QPushButton(widget);
        pushButton_volumn->setObjectName("pushButton_volumn");
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/new/prefix1/images/Volume.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_volumn->setIcon(icon5);

        horizontalLayout_2->addWidget(pushButton_volumn);

        horizontalSlider_volumn = new QSlider(widget);
        horizontalSlider_volumn->setObjectName("horizontalSlider_volumn");
        horizontalSlider_volumn->setMaximum(100);
        horizontalSlider_volumn->setValue(20);
        horizontalSlider_volumn->setOrientation(Qt::Horizontal);

        horizontalLayout_2->addWidget(horizontalSlider_volumn);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_name = new QLabel(widget);
        label_name->setObjectName("label_name");

        horizontalLayout->addWidget(label_name);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        horizontalSlider_pos = new QSlider(widget);
        horizontalSlider_pos->setObjectName("horizontalSlider_pos");
        horizontalSlider_pos->setOrientation(Qt::Horizontal);

        horizontalLayout->addWidget(horizontalSlider_pos);

        label_time = new QLabel(widget);
        label_time->setObjectName("label_time");

        horizontalLayout->addWidget(label_time);


        verticalLayout->addLayout(horizontalLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 680, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MP4\350\247\206\351\242\221\346\222\255\346\224\276\345\231\250", nullptr));
        pushButton_open->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200", nullptr));
        pushButton_play->setText(QCoreApplication::translate("MainWindow", "\346\222\255\346\224\276", nullptr));
        pushButton_pause->setText(QCoreApplication::translate("MainWindow", "\346\232\202\345\201\234", nullptr));
        pushButton_stop->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242", nullptr));
        pushButton_volumn->setText(QString());
        label_name->setText(QCoreApplication::translate("MainWindow", "\350\247\206\351\242\221\345\220\215\347\247\260", nullptr));
        label_time->setText(QCoreApplication::translate("MainWindow", "00:00|00:00", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
