#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"

#include <QLabel>
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QGridLayout>
#include <QStyle>
#include <QTimer>

static const int kGridColumns = 5; // скільки колонок у сітці місць

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupConnections();
    refreshDashboard();


    auto *refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &MainWindow::refreshDashboard);
    refreshTimer->start(5000); // оновлення кожні 5 секунд
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(ui->navHomeButton,     &QPushButton::clicked, this, [this]{
        setActiveNav(ui->navHomeButton);
        refreshDashboard();
    });
    connect(ui->navClientsButton,  &QPushButton::clicked, this, [this]{
        setActiveNav(ui->navClientsButton);
        // TODO: показати сторінку клієнтів
    });
    connect(ui->navTariffButton, &QPushButton::clicked, this, [this]{
        setActiveNav(ui->navTariffButton);
        // TODO: показати сторінку графіку
    });
    ui->navHomeButton->click();
    connect(ui->navSessionsButton, &QPushButton::clicked, this, [this]{
        setActiveNav(ui->navSessionsButton);
        // TODO: показати сторінку сесій
    });
    connect(ui->navBookingButton,  &QPushButton::clicked, this, [this]{
        setActiveNav(ui->navBookingButton);
        // TODO: показати сторінку бронювань
    });
}

void MainWindow::setActiveNav(QPushButton *active)
{
    const QList<QPushButton*> all {
        ui->navHomeButton,
        ui->navClientsButton,
        ui->navTariffButton,
        ui->navSessionsButton,
        ui->navBookingButton
    };
    for (QPushButton *b : all) {
        b->setProperty("active", b == active);
        // Перерендеримо стилі, щоб селектор [active="true"] спрацював
        b->style()->unpolish(b);
        b->style()->polish(b);
    }
}

void MainWindow::refreshDashboard()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    // --- Верхні картки статистики ---
    ui->seatsOccupiedValueLabel->setText(QString::number(dbm.countOccupiedPlaces()));
    ui->activeClientsValueLabel->setText(QString::number(dbm.countActiveClients()));
    ui->sessionsTodayValueLabel->setText(QString::number(dbm.countSessionsToday()));
    ui->revenueTodayValueLabel->setText(
        QString::number(dbm.revenueToday(), 'f', 0) + " ₴"
        );

    // --- Сітка місць ---
    clearSeatsGrid();
    const QList<PlaceInfo> places = dbm.fetchPlaces();
    for (int i = 0; i < places.size(); ++i) {
        QFrame *card = createSeatCard(places[i]);
        ui->seatsGridLayout->addWidget(card, i / kGridColumns, i % kGridColumns);
    }
}



void MainWindow::clearSeatsGrid()
{
    QLayoutItem *item;
    while ((item = ui->seatsGridLayout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
}

QFrame* MainWindow::createSeatCard(const PlaceInfo &p)
{
    // Кольори рамки та текст статусу
    QString border, statusText;
    if (p.displayStatus == "busy") {
        border     = "#ef4444";
        statusText = p.clientNickname.isEmpty() ? "Зайнято" : p.clientNickname;
    } else if (p.displayStatus == "booked") {
        border     = "#eab308";
        statusText = "Заброньовано";
    } else if (p.displayStatus == "inactive") {
        border     = "#52525b";
        statusText = "Не активне";
    } else { // free
        border     = "#22c55e";
        statusText = "Вільно";
    }

    auto *card = new QFrame;
    card->setObjectName("seatCard");
    card->setMinimumSize(210, 130);
    card->setStyleSheet(QString(
                            "QFrame#seatCard {"
                            "  background-color:#18181b;"
                            "  border:2px solid %1;"
                            "  border-radius:12px;"
                            "}"
                            "QFrame#seatCard QLabel { border:none; background:transparent; }"
                            ).arg(border));

    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(16, 14, 16, 14);
    lay->setSpacing(6);

    // Верхній рядок: "Місце #N" ... кольорова крапка
    auto *top = new QHBoxLayout;
    top->setContentsMargins(0, 0, 0, 0);
    auto *name = new QLabel(QString("Місце #%1").arg(p.placeNumber));
    name->setStyleSheet("color:#a1a1aa; font-size:13px;");
    auto *dot  = new QLabel("●");
    dot->setStyleSheet(QString("color:%1; font-size:14px;").arg(border));
    dot->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    top->addWidget(name);
    top->addStretch();
    top->addWidget(dot);
    lay->addLayout(top);

    // Бейдж тарифу (basic / consol / pro / vip)
    auto *badge = new QLabel(p.tariffName);
    badge->setAlignment(Qt::AlignCenter);
    badge->setFixedHeight(22);
    badge->setStyleSheet(
        "background-color:#7c5cff;"
        "color:white;"
        "border-radius:6px;"
        "padding:2px 10px;"
        "font-size:12px;"
        "font-weight:600;"
        );

    auto *badgeRow = new QHBoxLayout;
    badgeRow->setContentsMargins(0, 0, 0, 0);
    badgeRow->addWidget(badge);
    badgeRow->addStretch();
    lay->addLayout(badgeRow);

    // Статус / нікнейм
    auto *status = new QLabel(statusText);
    status->setStyleSheet("color:white; font-size:14px;");
    lay->addWidget(status);

    lay->addStretch();
    return card;
}