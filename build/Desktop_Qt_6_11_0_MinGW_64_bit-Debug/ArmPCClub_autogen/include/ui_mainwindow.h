/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QWidget *sidebar;
    QWidget *widget1;
    QVBoxLayout *verticalLayout;
    QLabel *label_2;
    QPushButton *pushButton_8;
    QPushButton *pushButton_9;
    QPushButton *pushButton_10;
    QPushButton *pushButton_11;
    QPushButton *pushButton_12;
    QPushButton *pushButton_13;
    QPushButton *pushButton_14;
    QWidget *widget_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1920, 1080);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(10, 10, 2061, 1071));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        sidebar = new QWidget(widget);
        sidebar->setObjectName("sidebar");
        sidebar->setMaximumSize(QSize(220, 16777215));
        sidebar->setStyleSheet(QString::fromUtf8("background-color: blue;"));
        widget1 = new QWidget(sidebar);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(13, 23, 179, 298));
        verticalLayout = new QVBoxLayout(widget1);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(widget1);
        label_2->setObjectName("label_2");
        label_2->setMaximumSize(QSize(16777215, 50));
        QFont font;
        font.setPointSize(20);
        font.setBold(true);
        label_2->setFont(font);

        verticalLayout->addWidget(label_2);

        pushButton_8 = new QPushButton(widget1);
        pushButton_8->setObjectName("pushButton_8");
        pushButton_8->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_8);

        pushButton_9 = new QPushButton(widget1);
        pushButton_9->setObjectName("pushButton_9");
        pushButton_9->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_9);

        pushButton_10 = new QPushButton(widget1);
        pushButton_10->setObjectName("pushButton_10");
        pushButton_10->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_10);

        pushButton_11 = new QPushButton(widget1);
        pushButton_11->setObjectName("pushButton_11");
        pushButton_11->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_11);

        pushButton_12 = new QPushButton(widget1);
        pushButton_12->setObjectName("pushButton_12");
        pushButton_12->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_12);

        pushButton_13 = new QPushButton(widget1);
        pushButton_13->setObjectName("pushButton_13");
        pushButton_13->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_13);

        pushButton_14 = new QPushButton(widget1);
        pushButton_14->setObjectName("pushButton_14");
        pushButton_14->setStyleSheet(QString::fromUtf8("background-color: transparent;"));

        verticalLayout->addWidget(pushButton_14);


        horizontalLayout->addWidget(sidebar);

        widget_2 = new QWidget(widget);
        widget_2->setObjectName("widget_2");
        widget_2->setStyleSheet(QString::fromUtf8("background-color: brown;"));

        horizontalLayout->addWidget(widget_2);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1920, 25));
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
        label_2->setText(QCoreApplication::translate("MainWindow", "Game Zone", nullptr));
        pushButton_8->setText(QCoreApplication::translate("MainWindow", "\320\223\320\276\320\273\320\276\320\262\320\275\320\260", nullptr));
        pushButton_9->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\321\226\321\224\320\275\321\202\320\270", nullptr));
        pushButton_10->setText(QCoreApplication::translate("MainWindow", "\320\241\320\265\321\201\321\226\321\227", nullptr));
        pushButton_11->setText(QCoreApplication::translate("MainWindow", "\320\221\321\200\320\276\320\275\321\216\320\262\320\260\320\275\320\275\321\217", nullptr));
        pushButton_12->setText(QCoreApplication::translate("MainWindow", "\320\242\320\260\321\200\320\270\321\204\320\270", nullptr));
        pushButton_13->setText(QCoreApplication::translate("MainWindow", "\320\234\321\226\321\201\321\206\321\217", nullptr));
        pushButton_14->setText(QCoreApplication::translate("MainWindow", "\320\227\320\262\321\226\321\202\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
