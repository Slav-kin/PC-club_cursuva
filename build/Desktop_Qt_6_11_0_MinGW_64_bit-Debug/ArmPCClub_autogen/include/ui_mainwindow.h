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
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *mainLayout;
    QFrame *sidebarFrame;
    QVBoxLayout *verticalLayout;
    QLabel *appTitleLabel;
    QPushButton *navHomeButton;
    QPushButton *navClientsButton;
    QPushButton *navTariffButton;
    QPushButton *navSessionsButton;
    QPushButton *navBookingButton;
    QPushButton *navPlaceButton;
    QPushButton *navZvitButton;
    QSpacerItem *verticalSpacer;
    QScrollArea *contentScrollArea;
    QWidget *scrollContent;
    QVBoxLayout *contentLayout;
    QVBoxLayout *headerLayout;
    QLabel *pageTitleLabel;
    QLabel *pageSubtitleLabel;
    QHBoxLayout *statsLayout;
    QFrame *statCardSeats;
    QVBoxLayout *statCardSeatsLayout;
    QLabel *seatsIconLabel;
    QLabel *seatsOccupiedValueLabel;
    QLabel *seatsOccupiedTextLabel;
    QFrame *statCardClients;
    QVBoxLayout *statCardClientsLayout;
    QLabel *clientsIconLabel;
    QLabel *activeClientsValueLabel;
    QLabel *activeClientsTextLabel;
    QFrame *statCardSessions;
    QVBoxLayout *statCardSessionsLayout;
    QLabel *sessionsIconLabel;
    QLabel *sessionsTodayValueLabel;
    QLabel *sessionsTodayTextLabel;
    QFrame *statCardRevenue;
    QVBoxLayout *statCardRevenueLayout;
    QLabel *revenueIconLabel;
    QLabel *revenueTodayValueLabel;
    QLabel *revenueTodayTextLabel;
    QFrame *seatsFrame;
    QVBoxLayout *seatsFrameLayout;
    QLabel *seatsTitleLabel;
    QScrollArea *seatsScrollArea;
    QWidget *seatsGridContainer;
    QGridLayout *seatsGridLayout;
    QHBoxLayout *legendLayout;
    QLabel *legendFreeLabel;
    QLabel *legendBusyLabel;
    QLabel *legendBookedLabel;
    QSpacerItem *legendSpacer;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1600, 900);
        MainWindow->setMinimumSize(QSize(1280, 720));
        MainWindow->setStyleSheet(QString::fromUtf8("/* ===== Global ===== */\n"
"QMainWindow,\n"
"QWidget#centralwidget,\n"
"QWidget#scrollContent {\n"
"    background-color: #0a0a0a;\n"
"    color: #fafafa;\n"
"    font-family: \"Segoe UI\", \"SF Pro Text\", \"Helvetica Neue\", sans-serif;\n"
"}\n"
"\n"
"QScrollArea {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"QScrollBar:vertical {\n"
"    background: transparent;\n"
"    width: 10px;\n"
"    margin: 0px;\n"
"}\n"
"QScrollBar::handle:vertical {\n"
"    background: #27272a;\n"
"    border-radius: 5px;\n"
"    min-height: 24px;\n"
"}\n"
"QScrollBar::handle:vertical:hover {\n"
"    background: #3f3f46;\n"
"}\n"
"QScrollBar::add-line:vertical,\n"
"QScrollBar::sub-line:vertical {\n"
"    height: 0px;\n"
"    background: transparent;\n"
"}\n"
"\n"
"/* ===== Sidebar ===== */\n"
"QFrame#sidebarFrame {\n"
"    background-color: #0d0d0d;\n"
"    border: none;\n"
"    border-right: 1px solid #1f1f1f;\n"
"}\n"
"\n"
"QLabel#appTitleLabel {\n"
"    color: #ffffff;\n"
"    font-size: 20px;\n"
""
                        "    font-weight: 700;\n"
"    padding: 6px 4px 18px 4px;\n"
"}\n"
"\n"
"QPushButton#navHomeButton,\n"
"QPushButton#navClientsButton,\n"
"QPushButton#navScheduleButton,\n"
"QPushButton#navSessionsButton,\n"
"QPushButton#navBookingButton {\n"
"    color: #a1a1aa;\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    text-align: left;\n"
"    padding: 12px 16px;\n"
"    border-radius: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton#navHomeButton:hover,\n"
"QPushButton#navClientsButton:hover,\n"
"QPushButton#navScheduleButton:hover,\n"
"QPushButton#navSessionsButton:hover,\n"
"QPushButton#navBookingButton:hover {\n"
"    background-color: #1a1a1a;\n"
"    color: #ffffff;\n"
"}\n"
"\n"
"QPushButton#navHomeButton[active=\"true\"],\n"
"QPushButton#navClientsButton[active=\"true\"],\n"
"QPushButton#navScheduleButton[active=\"true\"],\n"
"QPushButton#navSessionsButton[active=\"true\"],\n"
"QPushButton#navBookingButton[active=\"true\"] {\n"
"    background-color: #7c5cff;\n"
"    color: #ffffff;"
                        "\n"
"}\n"
"\n"
"/* ===== Page header ===== */\n"
"QLabel#pageTitleLabel {\n"
"    color: #ffffff;\n"
"    font-size: 30px;\n"
"    font-weight: 700;\n"
"}\n"
"QLabel#pageSubtitleLabel {\n"
"    color: #71717a;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"/* ===== Stat cards ===== */\n"
"QFrame#statCardSeats,\n"
"QFrame#statCardClients,\n"
"QFrame#statCardSessions,\n"
"QFrame#statCardRevenue {\n"
"    background-color: #18181b;\n"
"    border: 1px solid #27272a;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"QLabel[role=\"statIcon\"] {\n"
"    color: #a1a1aa;\n"
"    font-size: 22px;\n"
"}\n"
"QLabel[role=\"statValue\"] {\n"
"    color: #ffffff;\n"
"    font-size: 28px;\n"
"    font-weight: 700;\n"
"}\n"
"QLabel[role=\"statLabel\"] {\n"
"    color: #a1a1aa;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"/* ===== Hall scheme container ===== */\n"
"QFrame#seatsFrame {\n"
"    background-color: #161618;\n"
"    border: 1px solid #27272a;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"QLabel#seatsTitleLabel {\n"
"    color: #ffffff;"
                        "\n"
"    font-size: 20px;\n"
"    font-weight: 700;\n"
"}\n"
"\n"
"QScrollArea#seatsScrollArea {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"QWidget#seatsGridContainer {\n"
"    background-color: transparent;\n"
"}\n"
"\n"
"/* ===== Legend ===== */\n"
"QLabel[role=\"legend\"] {\n"
"    color: #a1a1aa;\n"
"    font-size: 13px;\n"
"}\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        mainLayout = new QHBoxLayout(centralwidget);
        mainLayout->setSpacing(0);
        mainLayout->setObjectName("mainLayout");
        mainLayout->setContentsMargins(0, 0, 0, 0);
        sidebarFrame = new QFrame(centralwidget);
        sidebarFrame->setObjectName("sidebarFrame");
        sidebarFrame->setMinimumSize(QSize(220, 0));
        sidebarFrame->setMaximumSize(QSize(220, 16777215));
        sidebarFrame->setFrameShape(QFrame::Shape::NoFrame);
        verticalLayout = new QVBoxLayout(sidebarFrame);
        verticalLayout->setObjectName("verticalLayout");
        appTitleLabel = new QLabel(sidebarFrame);
        appTitleLabel->setObjectName("appTitleLabel");

        verticalLayout->addWidget(appTitleLabel);

        navHomeButton = new QPushButton(sidebarFrame);
        navHomeButton->setObjectName("navHomeButton");
        navHomeButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navHomeButton->setProperty("active", QVariant(true));

        verticalLayout->addWidget(navHomeButton);

        navClientsButton = new QPushButton(sidebarFrame);
        navClientsButton->setObjectName("navClientsButton");
        navClientsButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navClientsButton->setProperty("active", QVariant(false));

        verticalLayout->addWidget(navClientsButton);

        navTariffButton = new QPushButton(sidebarFrame);
        navTariffButton->setObjectName("navTariffButton");
        navTariffButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navTariffButton->setProperty("active", QVariant(false));

        verticalLayout->addWidget(navTariffButton);

        navSessionsButton = new QPushButton(sidebarFrame);
        navSessionsButton->setObjectName("navSessionsButton");
        navSessionsButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navSessionsButton->setProperty("active", QVariant(false));

        verticalLayout->addWidget(navSessionsButton);

        navBookingButton = new QPushButton(sidebarFrame);
        navBookingButton->setObjectName("navBookingButton");
        navBookingButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navBookingButton->setProperty("active", QVariant(false));

        verticalLayout->addWidget(navBookingButton);

        navPlaceButton = new QPushButton(sidebarFrame);
        navPlaceButton->setObjectName("navPlaceButton");
        QPalette palette;
        QBrush brush(QColor(255, 255, 255, 255));
        brush.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::WindowText, brush);
        QBrush brush1(QColor(0, 0, 0, 0));
        brush1.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Button, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Light, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Midlight, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Dark, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Mid, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Text, brush);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::BrightText, brush);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ButtonText, brush);
        QBrush brush2(QColor(0, 0, 0, 255));
        brush2.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Base, brush2);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Window, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Shadow, brush2);
        QBrush brush3(QColor(0, 0, 0, 127));
        brush3.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::AlternateBase, brush3);
        QBrush brush4(QColor(255, 255, 220, 255));
        brush4.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ToolTipBase, brush4);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ToolTipText, brush2);
        QBrush brush5(QColor(255, 255, 255, 127));
        brush5.setStyle(Qt::BrushStyle::SolidPattern);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::PlaceholderText, brush5);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Accent, brush2);
#endif
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::WindowText, brush);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Button, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Light, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Midlight, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Dark, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Mid, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Text, brush);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::BrightText, brush);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ButtonText, brush);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Base, brush2);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Window, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Shadow, brush2);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::AlternateBase, brush3);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ToolTipBase, brush4);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ToolTipText, brush2);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::PlaceholderText, brush5);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Accent, brush2);
#endif
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::WindowText, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Button, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Light, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Midlight, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Dark, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Mid, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Text, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::BrightText, brush);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ButtonText, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Base, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Window, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Shadow, brush2);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::AlternateBase, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ToolTipBase, brush4);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ToolTipText, brush2);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::PlaceholderText, brush1);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Accent, brush1);
#endif
        navPlaceButton->setPalette(palette);
        navPlaceButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navPlaceButton->setMouseTracking(true);
        navPlaceButton->setStyleSheet(QString::fromUtf8(""));
        navPlaceButton->setProperty("active", QVariant(false));

        verticalLayout->addWidget(navPlaceButton);

        navZvitButton = new QPushButton(sidebarFrame);
        navZvitButton->setObjectName("navZvitButton");
        QPalette palette1;
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::WindowText, brush);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Button, brush1);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Light, brush1);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Midlight, brush1);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Dark, brush1);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Mid, brush1);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Text, brush);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::BrightText, brush);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ButtonText, brush);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Base, brush2);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Window, brush1);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Shadow, brush2);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::AlternateBase, brush3);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ToolTipBase, brush4);
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ToolTipText, brush2);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::PlaceholderText, brush5);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette1.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Accent, brush2);
#endif
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::WindowText, brush);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Button, brush1);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Light, brush1);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Midlight, brush1);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Dark, brush1);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Mid, brush1);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Text, brush);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::BrightText, brush);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ButtonText, brush);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Base, brush2);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Window, brush1);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Shadow, brush2);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::AlternateBase, brush3);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ToolTipBase, brush4);
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ToolTipText, brush2);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::PlaceholderText, brush5);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette1.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Accent, brush2);
#endif
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::WindowText, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Button, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Light, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Midlight, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Dark, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Mid, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Text, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::BrightText, brush);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ButtonText, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Base, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Window, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Shadow, brush2);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::AlternateBase, brush1);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ToolTipBase, brush4);
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ToolTipText, brush2);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::PlaceholderText, brush1);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette1.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Accent, brush1);
#endif
        navZvitButton->setPalette(palette1);
        navZvitButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        navZvitButton->setProperty("active", QVariant(false));

        verticalLayout->addWidget(navZvitButton);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        mainLayout->addWidget(sidebarFrame);

        contentScrollArea = new QScrollArea(centralwidget);
        contentScrollArea->setObjectName("contentScrollArea");
        contentScrollArea->setFrameShape(QFrame::Shape::NoFrame);
        contentScrollArea->setWidgetResizable(true);
        scrollContent = new QWidget();
        scrollContent->setObjectName("scrollContent");
        scrollContent->setGeometry(QRect(0, 0, 1380, 900));
        contentLayout = new QVBoxLayout(scrollContent);
        contentLayout->setSpacing(20);
        contentLayout->setObjectName("contentLayout");
        contentLayout->setContentsMargins(32, 28, 32, 20);
        headerLayout = new QVBoxLayout();
        headerLayout->setSpacing(4);
        headerLayout->setObjectName("headerLayout");
        pageTitleLabel = new QLabel(scrollContent);
        pageTitleLabel->setObjectName("pageTitleLabel");

        headerLayout->addWidget(pageTitleLabel);

        pageSubtitleLabel = new QLabel(scrollContent);
        pageSubtitleLabel->setObjectName("pageSubtitleLabel");

        headerLayout->addWidget(pageSubtitleLabel);


        contentLayout->addLayout(headerLayout);

        statsLayout = new QHBoxLayout();
        statsLayout->setSpacing(16);
        statsLayout->setObjectName("statsLayout");
        statCardSeats = new QFrame(scrollContent);
        statCardSeats->setObjectName("statCardSeats");
        statCardSeats->setMinimumSize(QSize(0, 110));
        statCardSeatsLayout = new QVBoxLayout(statCardSeats);
        statCardSeatsLayout->setSpacing(4);
        statCardSeatsLayout->setObjectName("statCardSeatsLayout");
        statCardSeatsLayout->setContentsMargins(20, 18, 20, 18);
        seatsIconLabel = new QLabel(statCardSeats);
        seatsIconLabel->setObjectName("seatsIconLabel");

        statCardSeatsLayout->addWidget(seatsIconLabel);

        seatsOccupiedValueLabel = new QLabel(statCardSeats);
        seatsOccupiedValueLabel->setObjectName("seatsOccupiedValueLabel");

        statCardSeatsLayout->addWidget(seatsOccupiedValueLabel);

        seatsOccupiedTextLabel = new QLabel(statCardSeats);
        seatsOccupiedTextLabel->setObjectName("seatsOccupiedTextLabel");

        statCardSeatsLayout->addWidget(seatsOccupiedTextLabel);


        statsLayout->addWidget(statCardSeats);

        statCardClients = new QFrame(scrollContent);
        statCardClients->setObjectName("statCardClients");
        statCardClients->setMinimumSize(QSize(0, 110));
        statCardClientsLayout = new QVBoxLayout(statCardClients);
        statCardClientsLayout->setSpacing(4);
        statCardClientsLayout->setObjectName("statCardClientsLayout");
        statCardClientsLayout->setContentsMargins(20, 18, 20, 18);
        clientsIconLabel = new QLabel(statCardClients);
        clientsIconLabel->setObjectName("clientsIconLabel");

        statCardClientsLayout->addWidget(clientsIconLabel);

        activeClientsValueLabel = new QLabel(statCardClients);
        activeClientsValueLabel->setObjectName("activeClientsValueLabel");

        statCardClientsLayout->addWidget(activeClientsValueLabel);

        activeClientsTextLabel = new QLabel(statCardClients);
        activeClientsTextLabel->setObjectName("activeClientsTextLabel");

        statCardClientsLayout->addWidget(activeClientsTextLabel);


        statsLayout->addWidget(statCardClients);

        statCardSessions = new QFrame(scrollContent);
        statCardSessions->setObjectName("statCardSessions");
        statCardSessions->setMinimumSize(QSize(0, 110));
        statCardSessionsLayout = new QVBoxLayout(statCardSessions);
        statCardSessionsLayout->setSpacing(4);
        statCardSessionsLayout->setObjectName("statCardSessionsLayout");
        statCardSessionsLayout->setContentsMargins(20, 18, 20, 18);
        sessionsIconLabel = new QLabel(statCardSessions);
        sessionsIconLabel->setObjectName("sessionsIconLabel");

        statCardSessionsLayout->addWidget(sessionsIconLabel);

        sessionsTodayValueLabel = new QLabel(statCardSessions);
        sessionsTodayValueLabel->setObjectName("sessionsTodayValueLabel");

        statCardSessionsLayout->addWidget(sessionsTodayValueLabel);

        sessionsTodayTextLabel = new QLabel(statCardSessions);
        sessionsTodayTextLabel->setObjectName("sessionsTodayTextLabel");

        statCardSessionsLayout->addWidget(sessionsTodayTextLabel);


        statsLayout->addWidget(statCardSessions);

        statCardRevenue = new QFrame(scrollContent);
        statCardRevenue->setObjectName("statCardRevenue");
        statCardRevenue->setMinimumSize(QSize(0, 110));
        statCardRevenueLayout = new QVBoxLayout(statCardRevenue);
        statCardRevenueLayout->setSpacing(4);
        statCardRevenueLayout->setObjectName("statCardRevenueLayout");
        statCardRevenueLayout->setContentsMargins(20, 18, 20, 18);
        revenueIconLabel = new QLabel(statCardRevenue);
        revenueIconLabel->setObjectName("revenueIconLabel");

        statCardRevenueLayout->addWidget(revenueIconLabel);

        revenueTodayValueLabel = new QLabel(statCardRevenue);
        revenueTodayValueLabel->setObjectName("revenueTodayValueLabel");

        statCardRevenueLayout->addWidget(revenueTodayValueLabel);

        revenueTodayTextLabel = new QLabel(statCardRevenue);
        revenueTodayTextLabel->setObjectName("revenueTodayTextLabel");

        statCardRevenueLayout->addWidget(revenueTodayTextLabel);


        statsLayout->addWidget(statCardRevenue);


        contentLayout->addLayout(statsLayout);

        seatsFrame = new QFrame(scrollContent);
        seatsFrame->setObjectName("seatsFrame");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(1);
        sizePolicy.setHeightForWidth(seatsFrame->sizePolicy().hasHeightForWidth());
        seatsFrame->setSizePolicy(sizePolicy);
        seatsFrameLayout = new QVBoxLayout(seatsFrame);
        seatsFrameLayout->setSpacing(16);
        seatsFrameLayout->setObjectName("seatsFrameLayout");
        seatsFrameLayout->setContentsMargins(24, 22, 24, 22);
        seatsTitleLabel = new QLabel(seatsFrame);
        seatsTitleLabel->setObjectName("seatsTitleLabel");

        seatsFrameLayout->addWidget(seatsTitleLabel);

        seatsScrollArea = new QScrollArea(seatsFrame);
        seatsScrollArea->setObjectName("seatsScrollArea");
        seatsScrollArea->setFrameShape(QFrame::Shape::NoFrame);
        seatsScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOff);
        seatsScrollArea->setWidgetResizable(true);
        seatsGridContainer = new QWidget();
        seatsGridContainer->setObjectName("seatsGridContainer");
        seatsGridContainer->setGeometry(QRect(0, 0, 1266, 480));
        seatsGridLayout = new QGridLayout(seatsGridContainer);
        seatsGridLayout->setSpacing(16);
        seatsGridLayout->setObjectName("seatsGridLayout");
        seatsGridLayout->setContentsMargins(0, 0, 0, 0);
        seatsScrollArea->setWidget(seatsGridContainer);

        seatsFrameLayout->addWidget(seatsScrollArea);


        contentLayout->addWidget(seatsFrame);

        legendLayout = new QHBoxLayout();
        legendLayout->setSpacing(24);
        legendLayout->setObjectName("legendLayout");
        legendLayout->setContentsMargins(4, 4, -1, -1);
        legendFreeLabel = new QLabel(scrollContent);
        legendFreeLabel->setObjectName("legendFreeLabel");

        legendLayout->addWidget(legendFreeLabel);

        legendBusyLabel = new QLabel(scrollContent);
        legendBusyLabel->setObjectName("legendBusyLabel");

        legendLayout->addWidget(legendBusyLabel);

        legendBookedLabel = new QLabel(scrollContent);
        legendBookedLabel->setObjectName("legendBookedLabel");

        legendLayout->addWidget(legendBookedLabel);

        legendSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        legendLayout->addItem(legendSpacer);


        contentLayout->addLayout(legendLayout);

        contentScrollArea->setWidget(scrollContent);

        mainLayout->addWidget(contentScrollArea);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Game Zone", nullptr));
        appTitleLabel->setText(QCoreApplication::translate("MainWindow", "Game Zone", nullptr));
        navHomeButton->setText(QCoreApplication::translate("MainWindow", "\320\223\320\276\320\273\320\276\320\262\320\275\320\260", nullptr));
        navClientsButton->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\321\226\321\224\320\275\321\202\320\270", nullptr));
        navTariffButton->setText(QCoreApplication::translate("MainWindow", "\320\242\320\260\321\200\320\270\321\204\320\270", nullptr));
        navSessionsButton->setText(QCoreApplication::translate("MainWindow", "\320\241\320\265\321\201\321\226\321\227", nullptr));
        navBookingButton->setText(QCoreApplication::translate("MainWindow", "\320\221\321\200\320\276\320\275\321\216\320\262\320\260\320\275\320\275\321\217", nullptr));
        navPlaceButton->setText(QCoreApplication::translate("MainWindow", "\320\234\321\226\321\201\321\206\321\217", nullptr));
        navZvitButton->setText(QCoreApplication::translate("MainWindow", "\320\227\320\262\321\226\321\202\320\270", nullptr));
        pageTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\223\320\276\320\273\320\276\320\262\320\275\320\260 \320\277\320\260\320\275\320\265\320\273\321\214", nullptr));
        pageSubtitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\236\320\263\320\273\321\217\320\264 \321\201\321\202\320\260\320\275\321\203 \321\226\320\263\321\200\320\276\320\262\320\276\320\263\320\276 \320\272\320\273\321\203\320\261\321\203", nullptr));
        seatsIconLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\226\245", nullptr));
        seatsIconLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statIcon", nullptr)));
        seatsOccupiedValueLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        seatsOccupiedValueLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statValue", nullptr)));
        seatsOccupiedTextLabel->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\271\320\275\321\217\321\202\320\276 \320\274\321\226\321\201\321\206\321\214", nullptr));
        seatsOccupiedTextLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statLabel", nullptr)));
        clientsIconLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\221\244", nullptr));
        clientsIconLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statIcon", nullptr)));
        activeClientsValueLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        activeClientsValueLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statValue", nullptr)));
        activeClientsTextLabel->setText(QCoreApplication::translate("MainWindow", "\320\220\320\272\321\202\320\270\320\262\320\275\321\226 \320\272\320\273\321\226\321\224\320\275\321\202\320\270", nullptr));
        activeClientsTextLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statLabel", nullptr)));
        sessionsIconLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\225\220", nullptr));
        sessionsIconLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statIcon", nullptr)));
        sessionsTodayValueLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        sessionsTodayValueLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statValue", nullptr)));
        sessionsTodayTextLabel->setText(QCoreApplication::translate("MainWindow", "\320\241\320\265\321\201\321\226\321\227 \321\201\321\214\320\276\320\263\320\276\320\264\320\275\321\226", nullptr));
        sessionsTodayTextLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statLabel", nullptr)));
        revenueIconLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\210", nullptr));
        revenueIconLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statIcon", nullptr)));
        revenueTodayValueLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        revenueTodayValueLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statValue", nullptr)));
        revenueTodayTextLabel->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\321\205\321\226\320\264 \321\201\321\214\320\276\320\263\320\276\320\264\320\275\321\226", nullptr));
        revenueTodayTextLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "statLabel", nullptr)));
        seatsTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\241\321\205\320\265\320\274\320\260 \320\267\320\260\320\273\321\203", nullptr));
        legendFreeLabel->setText(QCoreApplication::translate("MainWindow", "<html><span style='color:#22c55e; font-size:16px;'>\342\227\217</span>&nbsp;&nbsp;\320\222\321\226\320\273\321\214\320\275\320\276</html>", nullptr));
        legendFreeLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "legend", nullptr)));
        legendBusyLabel->setText(QCoreApplication::translate("MainWindow", "<html><span style='color:#ef4444; font-size:16px;'>\342\227\217</span>&nbsp;&nbsp;\320\227\320\260\320\271\320\275\321\217\321\202\320\276</html>", nullptr));
        legendBusyLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "legend", nullptr)));
        legendBookedLabel->setText(QCoreApplication::translate("MainWindow", "<html><span style='color:#eab308; font-size:16px;'>\342\227\217</span>&nbsp;&nbsp;\320\227\320\260\320\261\321\200\320\276\320\275\321\214\320\276\320\262\320\260\320\275\320\276</html>", nullptr));
        legendBookedLabel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "legend", nullptr)));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
