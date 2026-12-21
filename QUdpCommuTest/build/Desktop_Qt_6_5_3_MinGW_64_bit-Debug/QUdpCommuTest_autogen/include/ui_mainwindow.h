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
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpinBox *spinBoxBindPort;
    QLabel *label_2;
    QComboBox *comboBoxTargetIP;
    QLabel *label_3;
    QSpinBox *spinBoxTargetPort;
    QPushButton *pushButtonStart;
    QPushButton *pushButtonStop;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *lineEditInputMsg;
    QPushButton *pushButtonSendMsg;
    QPushButton *pushButtonBroadcastMsg;
    QPlainTextEdit *plainTextEditDispMsg;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(641, 450);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(10, 10, 621, 391));
        verticalLayout_2 = new QVBoxLayout(widget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(widget);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        spinBoxBindPort = new QSpinBox(widget);
        spinBoxBindPort->setObjectName("spinBoxBindPort");
        spinBoxBindPort->setMaximum(65535);
        spinBoxBindPort->setValue(6688);

        horizontalLayout->addWidget(spinBoxBindPort);

        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        comboBoxTargetIP = new QComboBox(widget);
        comboBoxTargetIP->setObjectName("comboBoxTargetIP");

        horizontalLayout->addWidget(comboBoxTargetIP);

        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");

        horizontalLayout->addWidget(label_3);

        spinBoxTargetPort = new QSpinBox(widget);
        spinBoxTargetPort->setObjectName("spinBoxTargetPort");
        spinBoxTargetPort->setMaximum(65535);
        spinBoxTargetPort->setValue(6699);

        horizontalLayout->addWidget(spinBoxTargetPort);

        pushButtonStart = new QPushButton(widget);
        pushButtonStart->setObjectName("pushButtonStart");

        horizontalLayout->addWidget(pushButtonStart);

        pushButtonStop = new QPushButton(widget);
        pushButtonStop->setObjectName("pushButtonStop");

        horizontalLayout->addWidget(pushButtonStop);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        lineEditInputMsg = new QLineEdit(widget);
        lineEditInputMsg->setObjectName("lineEditInputMsg");

        horizontalLayout_2->addWidget(lineEditInputMsg);

        pushButtonSendMsg = new QPushButton(widget);
        pushButtonSendMsg->setObjectName("pushButtonSendMsg");

        horizontalLayout_2->addWidget(pushButtonSendMsg);

        pushButtonBroadcastMsg = new QPushButton(widget);
        pushButtonBroadcastMsg->setObjectName("pushButtonBroadcastMsg");

        horizontalLayout_2->addWidget(pushButtonBroadcastMsg);


        verticalLayout->addLayout(horizontalLayout_2);


        verticalLayout_2->addLayout(verticalLayout);

        plainTextEditDispMsg = new QPlainTextEdit(widget);
        plainTextEditDispMsg->setObjectName("plainTextEditDispMsg");

        verticalLayout_2->addWidget(plainTextEditDispMsg);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 641, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "UDP\351\200\232\344\277\241\347\250\213\345\272\217\346\265\213\350\257\225", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\347\273\221\345\256\232\347\253\257\345\217\243\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\347\233\256\346\240\207IP\345\234\260\345\235\200\357\274\232", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\347\233\256\346\240\207\347\253\257\345\217\243\357\274\232", nullptr));
        pushButtonStart->setText(QCoreApplication::translate("MainWindow", "\345\220\257\345\212\250\346\234\215\345\212\241", nullptr));
        pushButtonStop->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242\346\234\215\345\212\241", nullptr));
        pushButtonSendMsg->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201\346\266\210\346\201\257", nullptr));
        pushButtonBroadcastMsg->setText(QCoreApplication::translate("MainWindow", "\345\271\277\346\222\255\346\266\210\346\201\257", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
