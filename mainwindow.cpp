#include "animationwidget.h"
#include "mainwindow.h"
#include "powerinfodialog.h"
#include "./ui_mainwindow.h"
#include <QCoreApplication>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    animWidget = new AnimationWidget(this);
    animWidget->setGeometry(100, 0, this->width() - 200, this->height());
    animWidget->show();    
    animWidget->setFrameFolders({"DOWN", "LEFT", "RIGHT", "UP"});

    animWidget->setMouseTrackingEnabled(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_LAB_1_clicked()
{
    if (animWidget) animWidget->stopAnimation();
    PowerInfoDialog *dialog = new PowerInfoDialog(this);
    dialog->exec();
    if (animWidget) animWidget->resumeAnimation();
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (animWidget) {
        QPoint localPos = event->pos(); // координаты мыши относительно MainWindow
        animWidget->setTargetPosition(localPos);
    }
}
