#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QToolButton>
#include <QComboBox>
#include <QLabel>
#include <QSpinBox>
#include <QGridLayout>
#include <QColorDialog>
#include <QToolBar>

#include "drawwidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void createToolBarFunc(); //创建工具条

private:
    DrawWidget *drawWidget;

    QGridLayout *glayout;

    QLabel *labelstyle;
    QComboBox *comboboxlabelstyle;

    QLabel *labelwidth;
    QSpinBox *spinboxlabelwidth;

    QLabel *labelcolor;
    QToolButton *colorbutton;

    QToolButton *clearbutton;

    QToolButton *savebutton;

    QToolButton *undobutton;

private slots:
    void dispstyle();
    void dispcolor();
};
#endif // MAINWINDOW_H
