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
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QComboBox *comboBoxIP;
    QLabel *label_2;
    QSpinBox *spinBoxPort;
    QPushButton *pushButton_Start;
    QPushButton *pushButton_Stop;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *lineEdit_InputMsg;
    QPushButton *pushButton_Send;
    QPlainTextEdit *plainTextEdit_DispMsg;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(701, 507);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(10, 10, 681, 451));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(widget);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        comboBoxIP = new QComboBox(widget);
        comboBoxIP->setObjectName("comboBoxIP");
        comboBoxIP->setIconSize(QSize(16, 16));

        horizontalLayout->addWidget(comboBoxIP);

        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        spinBoxPort = new QSpinBox(widget);
        spinBoxPort->setObjectName("spinBoxPort");
        spinBoxPort->setMaximum(65535);
        spinBoxPort->setValue(6688);

        horizontalLayout->addWidget(spinBoxPort);

        pushButton_Start = new QPushButton(widget);
        pushButton_Start->setObjectName("pushButton_Start");

        horizontalLayout->addWidget(pushButton_Start);

        pushButton_Stop = new QPushButton(widget);
        pushButton_Stop->setObjectName("pushButton_Stop");

        horizontalLayout->addWidget(pushButton_Stop);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        lineEdit_InputMsg = new QLineEdit(widget);
        lineEdit_InputMsg->setObjectName("lineEdit_InputMsg");

        horizontalLayout_2->addWidget(lineEdit_InputMsg);

        pushButton_Send = new QPushButton(widget);
        pushButton_Send->setObjectName("pushButton_Send");

        horizontalLayout_2->addWidget(pushButton_Send);


        verticalLayout->addLayout(horizontalLayout_2);

        plainTextEdit_DispMsg = new QPlainTextEdit(widget);
        plainTextEdit_DispMsg->setObjectName("plainTextEdit_DispMsg");
        plainTextEdit_DispMsg->setReadOnly(true);

        verticalLayout->addWidget(plainTextEdit_DispMsg);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 701, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\345\234\260\345\235\200\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\347\253\257\345\217\243\357\274\232", nullptr));
        pushButton_Start->setText(QCoreApplication::translate("MainWindow", "\345\220\257\345\212\250\346\234\215\345\212\241", nullptr));
        pushButton_Stop->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242\346\234\215\345\212\241", nullptr));
        pushButton_Send->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201\346\266\210\346\201\257", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
