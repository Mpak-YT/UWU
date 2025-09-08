/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QPushButton *LAB_1;
    QPushButton *LAB_2;
    QPushButton *LAB_3;
    QPushButton *LAB_4;
    QPushButton *LAB_5;
    QPushButton *LAB_6;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(900, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        LAB_1 = new QPushButton(centralwidget);
        LAB_1->setObjectName("LAB_1");
        LAB_1->setGeometry(QRect(0, 0, 100, 200));
        LAB_1->setInputMethodHints(Qt::InputMethodHint::ImhHiddenText);
        LAB_2 = new QPushButton(centralwidget);
        LAB_2->setObjectName("LAB_2");
        LAB_2->setGeometry(QRect(0, 200, 100, 200));
        LAB_3 = new QPushButton(centralwidget);
        LAB_3->setObjectName("LAB_3");
        LAB_3->setGeometry(QRect(0, 400, 100, 200));
        LAB_4 = new QPushButton(centralwidget);
        LAB_4->setObjectName("LAB_4");
        LAB_4->setGeometry(QRect(800, 0, 100, 200));
        LAB_5 = new QPushButton(centralwidget);
        LAB_5->setObjectName("LAB_5");
        LAB_5->setGeometry(QRect(800, 200, 100, 200));
        LAB_6 = new QPushButton(centralwidget);
        LAB_6->setObjectName("LAB_6");
        LAB_6->setGeometry(QRect(800, 400, 100, 200));
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        LAB_1->setText(QCoreApplication::translate("MainWindow", "LAB_1", nullptr));
        LAB_2->setText(QCoreApplication::translate("MainWindow", "LAB_2", nullptr));
        LAB_3->setText(QCoreApplication::translate("MainWindow", "LAB_3", nullptr));
        LAB_4->setText(QCoreApplication::translate("MainWindow", "LAB_4", nullptr));
        LAB_5->setText(QCoreApplication::translate("MainWindow", "LAB_5", nullptr));
        LAB_6->setText(QCoreApplication::translate("MainWindow", "LAB_6", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
