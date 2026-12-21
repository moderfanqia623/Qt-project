/********************************************************************************
** Form generated from reading UI file 'mainwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWIDGET_H
#define UI_MAINWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFontComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWidget
{
public:
    QTextBrowser *textBrowser_PrintMsg;
    QFontComboBox *fontComboBox_Font;
    QComboBox *comboBox_FontSize;
    QPushButton *pushButton_FontBold;
    QPushButton *pushButton_FontItalic;
    QPushButton *pushButton_FontUnderLine;
    QPushButton *pushButton_FontColor;
    QPushButton *pushButton_SendFile;
    QPushButton *pushButton_SaveRecord;
    QPushButton *pushButton_ClrearMsg;
    QTextEdit *textEdit_InputMsg;
    QPushButton *pushButton_SendMsg;
    QPushButton *pushButton_Exit;
    QTabWidget *tabWidget_UserInfo;
    QWidget *tab_userName;
    QWidget *tab_hostName;
    QWidget *tab_ip;
    QLabel *label_CountUser;

    void setupUi(QWidget *MainWidget)
    {
        if (MainWidget->objectName().isEmpty())
            MainWidget->setObjectName("MainWidget");
        MainWidget->resize(800, 600);
        textBrowser_PrintMsg = new QTextBrowser(MainWidget);
        textBrowser_PrintMsg->setObjectName("textBrowser_PrintMsg");
        textBrowser_PrintMsg->setGeometry(QRect(10, 10, 581, 371));
        fontComboBox_Font = new QFontComboBox(MainWidget);
        fontComboBox_Font->setObjectName("fontComboBox_Font");
        fontComboBox_Font->setGeometry(QRect(10, 390, 221, 22));
        comboBox_FontSize = new QComboBox(MainWidget);
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->addItem(QString());
        comboBox_FontSize->setObjectName("comboBox_FontSize");
        comboBox_FontSize->setGeometry(QRect(240, 390, 61, 22));
        pushButton_FontBold = new QPushButton(MainWidget);
        pushButton_FontBold->setObjectName("pushButton_FontBold");
        pushButton_FontBold->setGeometry(QRect(310, 390, 41, 23));
        pushButton_FontBold->setIconSize(QSize(32, 32));
        pushButton_FontItalic = new QPushButton(MainWidget);
        pushButton_FontItalic->setObjectName("pushButton_FontItalic");
        pushButton_FontItalic->setGeometry(QRect(350, 390, 41, 23));
        pushButton_FontItalic->setIconSize(QSize(32, 32));
        pushButton_FontUnderLine = new QPushButton(MainWidget);
        pushButton_FontUnderLine->setObjectName("pushButton_FontUnderLine");
        pushButton_FontUnderLine->setGeometry(QRect(390, 390, 41, 23));
        pushButton_FontUnderLine->setIconSize(QSize(32, 32));
        pushButton_FontColor = new QPushButton(MainWidget);
        pushButton_FontColor->setObjectName("pushButton_FontColor");
        pushButton_FontColor->setGeometry(QRect(430, 390, 41, 23));
        pushButton_FontColor->setIconSize(QSize(32, 32));
        pushButton_SendFile = new QPushButton(MainWidget);
        pushButton_SendFile->setObjectName("pushButton_SendFile");
        pushButton_SendFile->setGeometry(QRect(470, 390, 41, 23));
        pushButton_SendFile->setIconSize(QSize(32, 32));
        pushButton_SaveRecord = new QPushButton(MainWidget);
        pushButton_SaveRecord->setObjectName("pushButton_SaveRecord");
        pushButton_SaveRecord->setGeometry(QRect(510, 390, 41, 23));
        pushButton_SaveRecord->setIconSize(QSize(32, 32));
        pushButton_ClrearMsg = new QPushButton(MainWidget);
        pushButton_ClrearMsg->setObjectName("pushButton_ClrearMsg");
        pushButton_ClrearMsg->setGeometry(QRect(550, 390, 41, 23));
        pushButton_ClrearMsg->setIconSize(QSize(32, 32));
        textEdit_InputMsg = new QTextEdit(MainWidget);
        textEdit_InputMsg->setObjectName("textEdit_InputMsg");
        textEdit_InputMsg->setGeometry(QRect(10, 420, 581, 111));
        pushButton_SendMsg = new QPushButton(MainWidget);
        pushButton_SendMsg->setObjectName("pushButton_SendMsg");
        pushButton_SendMsg->setGeometry(QRect(380, 540, 75, 31));
        pushButton_Exit = new QPushButton(MainWidget);
        pushButton_Exit->setObjectName("pushButton_Exit");
        pushButton_Exit->setGeometry(QRect(510, 540, 75, 31));
        tabWidget_UserInfo = new QTabWidget(MainWidget);
        tabWidget_UserInfo->setObjectName("tabWidget_UserInfo");
        tabWidget_UserInfo->setGeometry(QRect(600, 10, 191, 521));
        tab_userName = new QWidget();
        tab_userName->setObjectName("tab_userName");
        tabWidget_UserInfo->addTab(tab_userName, QString());
        tab_hostName = new QWidget();
        tab_hostName->setObjectName("tab_hostName");
        tabWidget_UserInfo->addTab(tab_hostName, QString());
        tab_ip = new QWidget();
        tab_ip->setObjectName("tab_ip");
        tabWidget_UserInfo->addTab(tab_ip, QString());
        label_CountUser = new QLabel(MainWidget);
        label_CountUser->setObjectName("label_CountUser");
        label_CountUser->setGeometry(QRect(600, 550, 181, 16));
        QFont font;
        font.setPointSize(10);
        label_CountUser->setFont(font);

        retranslateUi(MainWidget);

        tabWidget_UserInfo->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWidget);
    } // setupUi

    void retranslateUi(QWidget *MainWidget)
    {
        MainWidget->setWindowTitle(QCoreApplication::translate("MainWidget", "\345\261\200\345\237\237\347\275\221\350\201\212\345\244\251\345\267\245\345\205\267", nullptr));
        comboBox_FontSize->setItemText(0, QCoreApplication::translate("MainWidget", "9", nullptr));
        comboBox_FontSize->setItemText(1, QCoreApplication::translate("MainWidget", "10", nullptr));
        comboBox_FontSize->setItemText(2, QCoreApplication::translate("MainWidget", "11", nullptr));
        comboBox_FontSize->setItemText(3, QCoreApplication::translate("MainWidget", "12", nullptr));
        comboBox_FontSize->setItemText(4, QCoreApplication::translate("MainWidget", "13", nullptr));
        comboBox_FontSize->setItemText(5, QCoreApplication::translate("MainWidget", "14", nullptr));
        comboBox_FontSize->setItemText(6, QCoreApplication::translate("MainWidget", "15", nullptr));
        comboBox_FontSize->setItemText(7, QCoreApplication::translate("MainWidget", "16", nullptr));
        comboBox_FontSize->setItemText(8, QCoreApplication::translate("MainWidget", "17", nullptr));
        comboBox_FontSize->setItemText(9, QCoreApplication::translate("MainWidget", "18", nullptr));
        comboBox_FontSize->setItemText(10, QCoreApplication::translate("MainWidget", "19", nullptr));
        comboBox_FontSize->setItemText(11, QCoreApplication::translate("MainWidget", "20", nullptr));
        comboBox_FontSize->setItemText(12, QCoreApplication::translate("MainWidget", "21", nullptr));
        comboBox_FontSize->setItemText(13, QCoreApplication::translate("MainWidget", "22", nullptr));
        comboBox_FontSize->setItemText(14, QCoreApplication::translate("MainWidget", "23", nullptr));
        comboBox_FontSize->setItemText(15, QCoreApplication::translate("MainWidget", "24", nullptr));

        pushButton_FontBold->setText(QCoreApplication::translate("MainWidget", "\345\212\240\347\262\227", nullptr));
        pushButton_FontItalic->setText(QCoreApplication::translate("MainWidget", "\346\226\234\344\275\223", nullptr));
        pushButton_FontUnderLine->setText(QCoreApplication::translate("MainWidget", "\344\270\213\345\210\222\347\272\277", nullptr));
        pushButton_FontColor->setText(QCoreApplication::translate("MainWidget", "\351\242\234\350\211\262", nullptr));
        pushButton_SendFile->setText(QCoreApplication::translate("MainWidget", "\345\217\221\344\273\266", nullptr));
        pushButton_SaveRecord->setText(QCoreApplication::translate("MainWidget", "\344\277\235\345\255\230", nullptr));
        pushButton_ClrearMsg->setText(QCoreApplication::translate("MainWidget", "\346\270\205\351\231\244", nullptr));
        pushButton_SendMsg->setText(QCoreApplication::translate("MainWidget", "\345\217\221\351\200\201\346\266\210\346\201\257", nullptr));
        pushButton_Exit->setText(QCoreApplication::translate("MainWidget", "\351\200\200\345\207\272\347\263\273\347\273\237", nullptr));
        tabWidget_UserInfo->setTabText(tabWidget_UserInfo->indexOf(tab_userName), QCoreApplication::translate("MainWidget", "\347\224\250\346\210\267\345\220\215\347\247\260", nullptr));
        tabWidget_UserInfo->setTabText(tabWidget_UserInfo->indexOf(tab_hostName), QCoreApplication::translate("MainWidget", "\344\270\273\346\234\272\345\220\215\347\247\260", nullptr));
        tabWidget_UserInfo->setTabText(tabWidget_UserInfo->indexOf(tab_ip), QCoreApplication::translate("MainWidget", "IP\345\234\260\345\235\200", nullptr));
        label_CountUser->setText(QCoreApplication::translate("MainWidget", "\345\275\223\345\211\215\345\234\250\347\272\277\347\224\250\346\210\267\357\274\2320\344\272\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWidget: public Ui_MainWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWIDGET_H
