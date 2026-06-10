#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"
#include "clientdialog.h"
#include "sessiondialog.h"
#include "bookingdialog.h"
#include "placedialog.h"
#include "tarifdialog.h"
#include "logger.h"

#include <QDesktopServices>
#include <QUrl>

#include <QLabel>
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QGridLayout>
#include <QStyle>
#include <QStackedWidget>
#include <QLineEdit>
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>
#include <QLocale>
#include <QLayout>
#include <QPainter>

// ── Кастомний бар-чарт через eventFilter ────────────────────────────────────
class BarChartFilter : public QObject
{
public:
    explicit BarChartFilter(QObject *parent = nullptr) : QObject(parent) {}
protected:
    bool eventFilter(QObject *obj, QEvent *ev) override
    {
        if (ev->type() == QEvent::Paint) {
            auto *w = qobject_cast<QWidget*>(obj);
            if (!w) return false;

            const QVariantList vals   = w->property("chartValues").toList();
            const QVariantList lbls   = w->property("chartLabels").toList();
            if (vals.isEmpty()) return false;

            QPainter p(w);
            p.setRenderHint(QPainter::Antialiasing);

            const int W = w->width(), H = w->height();
            const int padL = 10, padR = 10, padT = 10, padB = 28;
            const int chartW = W - padL - padR;
            const int chartH = H - padT - padB;

            double maxVal = 0;
            for (const QVariant &v : vals) maxVal = qMax(maxVal, v.toDouble());
            if (maxVal <= 0) maxVal = 1;

            const int n = vals.size();
            const double barW = qMax(4.0, (double)chartW / n * 0.65);
            const double gap  = (double)chartW / n;

            for (int i = 0; i < n; ++i) {
                const double val   = vals[i].toDouble();
                const double ratio = val / maxVal;
                const int    bh    = qMax(2, (int)(chartH * ratio));
                const int    x     = padL + (int)(i * gap + (gap - barW) / 2);
                const int    y     = padT + chartH - bh;

                // Бар з градієнтом
                QLinearGradient grad(x, y, x, y + bh);
                grad.setColorAt(0.0, QColor("#7c5cff"));
                grad.setColorAt(1.0, QColor("#4c3599"));
                p.setBrush(grad);
                p.setPen(Qt::NoPen);
                p.drawRoundedRect(x, y, (int)barW, bh, 3, 3);

                // Підпис дати
                if (i < lbls.size()) {
                    p.setPen(QColor("#52525b"));
                    p.setFont(QFont("Segoe UI", 8));
                    const QString lbl = lbls[i].toString();
                    p.drawText(x - 4, padT + chartH + 16, (int)barW + 8, 14,
                               Qt::AlignHCenter, lbl);
                }
            }
            return true;
        }
        return false;
    }
};

static BarChartFilter *g_barFilter = nullptr;

// ────────────────────────────────────────────────────────────────────────────

static const int kGridColumns = 5;

// ── утиліта: форматування тривалості сесії ──────────────────────────────────
static QString formatDuration(qint64 seconds)
{
    if (seconds < 0) seconds = 0;
    const qint64 days  = seconds / 86400;
    const qint64 hours = (seconds % 86400) / 3600;
    const qint64 mins  = (seconds % 3600) / 60;
    const qint64 secs  =  seconds % 60;
    if (days > 0)
        return QString("%1.%2:%3:%4").arg(days)
            .arg(hours, 2, 10, QChar('0'))
            .arg(mins,  2, 10, QChar('0'))
            .arg(secs,  2, 10, QChar('0'));
    return QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(mins,  2, 10, QChar('0'))
        .arg(secs,  2, 10, QChar('0'));
}

// ── Конструктор / деструктор ─────────────────────────────────────────────────
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    g_barFilter = new BarChartFilter(this);
    ui->reportBarChart->installEventFilter(g_barFilter);
    setupConnections();
    setActivePage(0, ui->navHomeButton);
    refreshDashboard();

    // Авто-оновлення сторінки сесій кожні 5 с (тільки коли вона видима)
    sessionsRefreshTimer = new QTimer(this);
    connect(sessionsRefreshTimer, &QTimer::timeout, this, [this] {
        if (ui->pagesStack->currentWidget() == ui->sessionsPage)
            refreshSessions();
    });
    sessionsRefreshTimer->start(5000);
}

MainWindow::~MainWindow() { delete ui; }

// ── Підключення сигналів ─────────────────────────────────────────────────────
void MainWindow::setupConnections()
{
    connect(ui->navHomeButton,     &QPushButton::clicked, this, [this] { setActivePage(0, ui->navHomeButton);     refreshDashboard(); });
    connect(ui->navClientsButton,  &QPushButton::clicked, this, [this] { setActivePage(1, ui->navClientsButton);  refreshClients();   });
    connect(ui->navTariffsButton,  &QPushButton::clicked, this, [this] { setActivePage(2, ui->navTariffsButton);  refreshTariffs();  });
    connect(ui->navPlacesButton,   &QPushButton::clicked, this, [this] { setActivePage(3, ui->navPlacesButton);   refreshPlaces();   });
    connect(ui->navSessionsButton, &QPushButton::clicked, this, [this] { setActivePage(4, ui->navSessionsButton); refreshSessions();  });
    connect(ui->navBookingButton,  &QPushButton::clicked, this, [this] { setActivePage(5, ui->navBookingButton);  refreshBookings();  });
    connect(ui->navReportButton,   &QPushButton::clicked, this, [this] { setActivePage(6, ui->navReportButton);   refreshReport(); });

    connect(ui->addClientButton,   &QPushButton::clicked, this, &MainWindow::onAddClientClicked);
    connect(ui->clientsSearchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    connect(ui->newSessionButton,  &QPushButton::clicked, this, &MainWindow::onNewSessionClicked);
    connect(ui->newBookingButton,  &QPushButton::clicked, this, &MainWindow::onNewBookingClicked);
    connect(ui->addPlaceButton,    &QPushButton::clicked, this, &MainWindow::onAddPlaceClicked);
    connect(ui->addTariffButton,   &QPushButton::clicked, this, &MainWindow::onAddTariffClicked);

    // Report period buttons
    auto connectPeriod = [this](QPushButton *btn) {
        connect(btn, &QPushButton::clicked, this, [this, btn] {
            ui->reportPeriodDay  ->setChecked(btn == ui->reportPeriodDay);
            ui->reportPeriodWeek ->setChecked(btn == ui->reportPeriodWeek);
            ui->reportPeriodMonth->setChecked(btn == ui->reportPeriodMonth);
            ui->reportPeriodAll  ->setChecked(btn == ui->reportPeriodAll);
            refreshReport();
        });
    };
    connectPeriod(ui->reportPeriodDay);
    connectPeriod(ui->reportPeriodWeek);
    connectPeriod(ui->reportPeriodMonth);
    connectPeriod(ui->reportPeriodAll);

    connect(ui->reportOpenLogBtn, &QPushButton::clicked, this, [this] {
        QDesktopServices::openUrl(QUrl::fromLocalFile(Logger::instance().logFilePath()));
    });
}

void MainWindow::setActivePage(int pageIndex, QPushButton *navButton)
{
    ui->pagesStack->setCurrentIndex(pageIndex);
    const QList<QPushButton*> all {
        ui->navHomeButton, ui->navClientsButton, ui->navTariffsButton,
        ui->navPlacesButton, ui->navSessionsButton, ui->navBookingButton,
        ui->navReportButton
    };
    for (QPushButton *b : all) {
        b->setProperty("active", b == navButton);
        b->style()->unpolish(b);
        b->style()->polish(b);
    }
}

void MainWindow::clearLayout(QLayout *layout)
{
    if (!layout) return;
    QLayoutItem *item;
    while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
}

// ── DASHBOARD ────────────────────────────────────────────────────────────────
void MainWindow::refreshDashboard()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    ui->seatsOccupiedValueLabel->setText(QString::number(dbm.countOccupiedPlaces()));
    ui->activeClientsValueLabel->setText(QString::number(dbm.countActiveClients()));
    ui->sessionsTodayValueLabel->setText(QString::number(dbm.countSessionsToday()));
    ui->revenueTodayValueLabel->setText(QString::number(dbm.revenueToday(), 'f', 0) + " ₴");

    clearLayout(ui->seatsGridLayout);
    const QList<PlaceInfo> places = dbm.fetchPlaces();
    for (int i = 0; i < places.size(); ++i)
        ui->seatsGridLayout->addWidget(createSeatCard(places[i]), i / kGridColumns, i % kGridColumns);
}

QFrame* MainWindow::createSeatCard(const PlaceInfo &p)
{
    QString border, statusText;
    if (p.displayStatus == "busy")          { border = "#ef4444"; statusText = p.clientNickname.isEmpty() ? "Зайнято" : p.clientNickname; }
    else if (p.displayStatus == "booked")   { border = "#eab308"; statusText = "Заброньовано"; }
    else if (p.displayStatus == "inactive") { border = "#52525b"; statusText = "Не активне"; }
    else                                    { border = "#22c55e"; statusText = "Вільно"; }

    auto *card = new QFrame;
    card->setObjectName("seatCard");
    card->setMinimumSize(210, 130);
    card->setStyleSheet(QString(
        "QFrame#seatCard { background-color:#18181b; border:2px solid %1; border-radius:12px; }"
        "QFrame#seatCard QLabel { border:none; background:transparent; }").arg(border));

    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(16, 14, 16, 14);
    lay->setSpacing(6);

    auto *top = new QHBoxLayout; top->setContentsMargins(0,0,0,0);
    auto *name = new QLabel(QString("Місце #%1").arg(p.placeNumber));
    name->setStyleSheet("color:#a1a1aa; font-size:13px;");
    auto *dot = new QLabel("●");
    dot->setStyleSheet(QString("color:%1; font-size:14px;").arg(border));
    dot->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    top->addWidget(name); top->addStretch(); top->addWidget(dot);
    lay->addLayout(top);

    auto *badge = new QLabel(p.tariffName);
    badge->setAlignment(Qt::AlignCenter); badge->setFixedHeight(22);
    badge->setStyleSheet("background-color:#7c5cff; color:white; border-radius:6px; "
                         "padding:2px 10px; font-size:12px; font-weight:600;");
    auto *br = new QHBoxLayout; br->setContentsMargins(0,0,0,0);
    br->addWidget(badge); br->addStretch();
    lay->addLayout(br);

    auto *status = new QLabel(statusText);
    status->setStyleSheet("color:white; font-size:14px;");
    lay->addWidget(status);
    lay->addStretch();
    return card;
}

// ── CLIENTS ──────────────────────────────────────────────────────────────────
void MainWindow::refreshClients()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;
    clearLayout(ui->clientsListLayout);
    for (const ClientInfo &c : dbm.fetchClients(ui->clientsSearchEdit->text()))
        ui->clientsListLayout->addWidget(createClientRow(c));
    ui->clientsListLayout->addStretch();
}

QFrame* MainWindow::createClientRow(const ClientInfo &c)
{
    auto *row = new QFrame;
    row->setObjectName("clientRow");
    row->setMinimumHeight(64);
    row->setStyleSheet(
        "QFrame#clientRow { background-color:transparent; border:none; border-bottom:1px solid #27272a; }"
        "QFrame#clientRow QLabel { background:transparent; border:none; }"
        "QFrame#clientRow:hover { background-color:#1a1a1d; }");

    auto *lay = new QHBoxLayout(row);
    lay->setContentsMargins(24, 12, 24, 12); lay->setSpacing(0);

    // Ім'я + нікнейм
    auto *cCell = new QVBoxLayout; cCell->setSpacing(2);
    auto *nameLbl = new QLabel(QString("%1  %2").arg(c.firstName, c.lastName).trimmed().isEmpty()
                                   ? "—" : QString("%1  %2").arg(c.firstName, c.lastName).trimmed());
    nameLbl->setStyleSheet("color:#ffffff; font-size:14px; font-weight:600;");
    auto *nickLbl = new QLabel(c.nickname.isEmpty() ? "" : "@ " + c.nickname);
    nickLbl->setStyleSheet("color:#71717a; font-size:13px;");
    cCell->addWidget(nameLbl); cCell->addWidget(nickLbl);
    auto *cCellW = new QWidget; cCellW->setLayout(cCell);
    cCellW->setMinimumWidth(240); cCellW->setMaximumWidth(240);
    lay->addWidget(cCellW);

    // Контакти
    auto *conCell = new QVBoxLayout; conCell->setSpacing(4);
    auto mkCon = [](const QString &icon, const QString &text) {
        auto *w = new QWidget;
        auto *l = new QHBoxLayout(w); l->setContentsMargins(0,0,0,0); l->setSpacing(8);
        auto *i = new QLabel(icon); i->setStyleSheet("color:#a1a1aa; font-size:14px;"); i->setFixedWidth(18);
        auto *t = new QLabel(text); t->setStyleSheet("color:#fafafa; font-size:13px;");
        l->addWidget(i); l->addWidget(t); l->addStretch();
        return w;
    };
    conCell->addWidget(mkCon("✉", c.email));
    conCell->addWidget(mkCon("☎", c.phone));
    auto *conCellW = new QWidget; conCellW->setLayout(conCell);
    conCellW->setMinimumWidth(260); conCellW->setMaximumWidth(260);
    lay->addWidget(conCellW);

    // Баланс
    auto *balLbl = new QLabel(QLocale(QLocale::Ukrainian).toString(c.balance, 'f', 2));
    balLbl->setStyleSheet("color:#22c55e; font-size:14px; font-weight:600;");
    balLbl->setMinimumWidth(120); balLbl->setMaximumWidth(120);
    lay->addWidget(balLbl);

    // Статус
    auto *badge = new QLabel(c.status);
    badge->setAlignment(Qt::AlignCenter); badge->setFixedHeight(24);
    badge->setMinimumWidth(72); badge->setMaximumWidth(90);
    badge->setStyleSheet(c.status == "inactive"
        ? "color:#ef4444; background-color:rgba(239,68,68,0.15); border:1px solid rgba(239,68,68,0.3); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;"
        : "color:#22c55e; background-color:rgba(34,197,94,0.15); border:1px solid rgba(34,197,94,0.3); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;");
    auto *bWrap = new QWidget; bWrap->setMinimumWidth(120); bWrap->setMaximumWidth(120);
    auto *bLay  = new QHBoxLayout(bWrap); bLay->setContentsMargins(0,0,0,0);
    bLay->addWidget(badge); bLay->addStretch();
    lay->addWidget(bWrap);

    // Редагувати
    auto *editBtn = new QPushButton("Редагувати");
    editBtn->setCursor(Qt::PointingHandCursor); editBtn->setFlat(true);
    editBtn->setStyleSheet(
        "QPushButton { color:#7c5cff; background:transparent; border:none; font-size:13px; font-weight:600; text-align:left; padding:0; }"
        "QPushButton:hover { color:#9b80ff; text-decoration:underline; }");
    editBtn->setMinimumWidth(100); editBtn->setMaximumWidth(100);
    const int cid = c.id;
    connect(editBtn, &QPushButton::clicked, this, [this, cid] { onEditClient(cid); });
    lay->addWidget(editBtn);
    return row;
}

void MainWindow::onAddClientClicked()
{
    ClientDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    QString err;
    if (!DatabaseManager::instance().insertClient(dlg.client(), &err)) {
        QMessageBox::warning(this, "Помилка",
            err.contains("UNIQUE", Qt::CaseInsensitive)
                ? "Такий нікнейм, email або телефон уже існує."
                : "Не вдалося додати клієнта.\n\n" + err);
        return;
    }
    LOG_CLIENT(QString("Додано клієнта: %1 %2 (@%3)")
               .arg(dlg.client().firstName, dlg.client().lastName, dlg.client().nickname));
    refreshClients();
}

void MainWindow::onEditClient(int clientId)
{
    ClientInfo target;
    bool found = false;
    for (const ClientInfo &c : DatabaseManager::instance().fetchClients()) {
        if (c.id == clientId) { target = c; found = true; break; }
    }
    if (!found) return;
    ClientDialog dlg(this); dlg.setClient(target);
    if (dlg.exec() != QDialog::Accepted) return;
    QString err;
    if (!DatabaseManager::instance().updateClient(dlg.client(), &err)) {
        QMessageBox::warning(this, "Помилка",
            err.contains("UNIQUE", Qt::CaseInsensitive)
                ? "Такий нікнейм, email або телефон уже існує в іншого клієнта."
                : "Не вдалося зберегти зміни.\n\n" + err);
        return;
    }
    LOG_CLIENT(QString("Змінено клієнта id=%1: %2 %3")
               .arg(dlg.client().id).arg(dlg.client().firstName, dlg.client().lastName));
    refreshClients();
}

void MainWindow::onSearchTextChanged(const QString &) { refreshClients(); }

// ── SESSIONS ─────────────────────────────────────────────────────────────────
void MainWindow::refreshSessions()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    ui->sessActiveValueLabel->setText(QString::number(dbm.countActiveSessions()));
    ui->sessEarnedValueLabel->setText(QString::number(dbm.earnedToday(), 'f', 0));
    ui->sessTotalValueLabel ->setText(QString::number(dbm.countTotalSessionsToday()));

    clearLayout(ui->sessionsListLayout);
    for (const SessionInfo &s : dbm.fetchSessions())
        ui->sessionsListLayout->addWidget(createSessionRow(s));
    ui->sessionsListLayout->addStretch();
}

QFrame* MainWindow::createSessionRow(const SessionInfo &s)
{
    auto *row = new QFrame;
    row->setObjectName("sessionRow");
    row->setMinimumHeight(54);
    row->setStyleSheet(
        "QFrame#sessionRow { background-color:transparent; border:none; border-bottom:1px solid #27272a; }"
        "QFrame#sessionRow QLabel { background:transparent; border:none; }"
        "QFrame#sessionRow:hover { background-color:#1a1a1d; }");

    auto *lay = new QHBoxLayout(row);
    lay->setContentsMargins(24, 10, 24, 10); lay->setSpacing(0);

    auto mkCell = [](const QString &text, int minW, int maxW, const QString &css) {
        auto *l = new QLabel(text);
        l->setStyleSheet(css);
        l->setMinimumWidth(minW);
        if (maxW > 0) l->setMaximumWidth(maxW);
        return l;
    };
    const QString wh = "color:#fafafa; font-size:14px;";
    const QString mu = "color:#a1a1aa; font-size:14px;";

    lay->addWidget(mkCell(QString::number(s.id), 50, 50, wh));
    lay->addWidget(mkCell(s.clientFullName.isEmpty() ? "—" : s.clientFullName, 180, 0, wh));
    lay->addWidget(mkCell(QString::number(s.placeNumber), 70, 70, wh));

    const QDateTime startDt = QDateTime::fromString(s.startSessionRaw, "yyyy-MM-dd HH:mm:ss");
    lay->addWidget(mkCell(startDt.isValid() ? startDt.toString("HH:mm") : "—", 110, 110, wh));

    qint64 elapsed = 0;
    if (startDt.isValid()) {
        QDateTime endDt = (s.status == "active") ? QDateTime::currentDateTime()
                          : (!s.endSessionRaw.isEmpty() ? QDateTime::fromString(s.endSessionRaw, "yyyy-MM-dd HH:mm:ss") : QDateTime());
        if (endDt.isValid()) elapsed = startDt.secsTo(endDt);
    }
    lay->addWidget(mkCell(formatDuration(elapsed), 130, 130, wh));
    lay->addWidget(mkCell(s.gameAccount.isEmpty() ? "—" : s.gameAccount, 90, 90, mu));
    lay->addWidget(mkCell(QLocale(QLocale::Ukrainian).toString(s.totalPrice, 'f', 2), 110, 110, wh));

    // Статус-бейдж
    auto *badge = new QLabel(s.status);
    badge->setAlignment(Qt::AlignCenter); badge->setFixedHeight(24);
    badge->setMinimumWidth(80); badge->setMaximumWidth(96);
    badge->setStyleSheet(s.status == "active"
        ? "color:#22c55e; background-color:rgba(34,197,94,0.15); border:1px solid rgba(34,197,94,0.3); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;"
        : s.status == "completed"
            ? "color:#a1a1aa; background-color:rgba(161,161,170,0.12); border:1px solid rgba(161,161,170,0.25); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;"
            : "color:#ef4444; background-color:rgba(239,68,68,0.15); border:1px solid rgba(239,68,68,0.3); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;");
    auto *bWrap = new QWidget; bWrap->setMinimumWidth(110); bWrap->setMaximumWidth(110);
    auto *bLay  = new QHBoxLayout(bWrap); bLay->setContentsMargins(0,0,0,0);
    bLay->addWidget(badge); bLay->addStretch();
    lay->addWidget(bWrap);

    // Дія
    if (s.status == "active") {
        auto *btn = new QPushButton("Завершити");
        btn->setCursor(Qt::PointingHandCursor); btn->setFlat(true);
        btn->setStyleSheet(
            "QPushButton { color:#7c5cff; background:transparent; border:none; font-size:13px; font-weight:600; text-align:left; padding:0; }"
            "QPushButton:hover { color:#9b80ff; text-decoration:underline; }");
        btn->setMinimumWidth(110);
        const int sid = s.id;
        connect(btn, &QPushButton::clicked, this, [this, sid] { onEndSession(sid); });
        lay->addWidget(btn);
    } else {
        auto *dash = new QLabel("—");
        dash->setStyleSheet("color:#52525b; font-size:14px;");
        dash->setMinimumWidth(110);
        lay->addWidget(dash);
    }
    return row;
}

void MainWindow::onNewSessionClicked()
{
    SessionDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    if (dlg.selectedClientId() <= 0 || dlg.selectedPlaceId() <= 0 || dlg.selectedTariffId() <= 0) {
        QMessageBox::warning(this, "Помилка", "Заповніть усі поля.");
        return;
    }
    QString err;
    if (!DatabaseManager::instance().createSession(dlg.selectedClientId(), dlg.selectedPlaceId(),
                                                    dlg.selectedTariffId(), dlg.selectedGameAccount(), &err)) {
        QMessageBox::warning(this, "Помилка", "Не вдалося створити сесію.\n\n" + err);
        return;
    }
    LOG_SESSION(QString("Розпочато сесію: клієнт id=%1, місце id=%2, аккаунт=%3")
                .arg(dlg.selectedClientId()).arg(dlg.selectedPlaceId()).arg(dlg.selectedGameAccount()));
    refreshSessions();
    refreshDashboard();
}

void MainWindow::onEndSession(int sessionId)
{
    if (QMessageBox::question(this, "Завершити сесію",
            "Завершити цю сесію та розрахувати вартість?",
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) return;
    QString err;
    if (!DatabaseManager::instance().endSession(sessionId, &err)) {
        QMessageBox::warning(this, "Помилка", "Не вдалося завершити сесію.\n\n" + err);
        return;
    }
    LOG_SESSION(QString("Завершено сесію id=%1").arg(sessionId));
    refreshSessions();
    refreshDashboard();
}

// ── BOOKINGS ─────────────────────────────────────────────────────────────────
void MainWindow::refreshBookings()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    ui->bookActiveValueLabel->setText(QString::number(dbm.countActiveBookings()));
    ui->bookSoonValueLabel  ->setText(QString::number(dbm.countSoonBookings()));
    ui->bookTotalValueLabel ->setText(QString::number(dbm.countTotalBookings()));

    clearLayout(ui->bookingListLayout);
    for (const BookingInfo &b : dbm.fetchBookings())
        ui->bookingListLayout->addWidget(createBookingRow(b));
    ui->bookingListLayout->addStretch();
}

QFrame* MainWindow::createBookingRow(const BookingInfo &b)
{
    auto *row = new QFrame;
    row->setObjectName("bookingRow");
    row->setMinimumHeight(54);
    row->setStyleSheet(
        "QFrame#bookingRow { background-color:transparent; border:none; border-bottom:1px solid #27272a; }"
        "QFrame#bookingRow QLabel { background:transparent; border:none; }"
        "QFrame#bookingRow:hover { background-color:#1a1a1d; }");

    auto *lay = new QHBoxLayout(row);
    lay->setContentsMargins(24, 10, 24, 10); lay->setSpacing(0);

    auto mkCell = [](const QString &text, int minW, int maxW, const QString &css) {
        auto *l = new QLabel(text);
        l->setStyleSheet(css);
        l->setMinimumWidth(minW);
        if (maxW > 0) l->setMaximumWidth(maxW);
        return l;
    };
    const QString wh = "color:#fafafa; font-size:14px;";

    lay->addWidget(mkCell(QString::number(b.id), 50, 50, wh));
    lay->addWidget(mkCell(b.clientFullName.isEmpty() ? "—" : b.clientFullName, 160, 0, wh));
    lay->addWidget(mkCell(QString::number(b.placeNumber), 70, 70, wh));

    const QDateTime dt = QDateTime::fromString(b.bookTimeRaw, "yyyy-MM-dd HH:mm:ss");
    lay->addWidget(mkCell(dt.isValid() ? dt.toString("dd.MM.yyyy") : "—", 120, 120, wh));
    lay->addWidget(mkCell(dt.isValid() ? dt.toString("HH:mm") : "—",      110, 110, wh));
    lay->addWidget(mkCell(QString("%1 годин").arg(b.bookLengthMinutes / 60), 110, 110, wh));

    // Статус-бейдж
    auto *badge = new QLabel(b.status);
    badge->setAlignment(Qt::AlignCenter); badge->setFixedHeight(24);
    badge->setMinimumWidth(80); badge->setMaximumWidth(96);
    badge->setStyleSheet(b.status == "active"
        ? "color:#22c55e; background-color:rgba(34,197,94,0.15); border:1px solid rgba(34,197,94,0.3); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;"
        : b.status == "completed"
            ? "color:#7c5cff; background-color:rgba(124,92,255,0.15); border:1px solid rgba(124,92,255,0.3); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;"
            : "color:#a1a1aa; background-color:rgba(161,161,170,0.12); border:1px solid rgba(161,161,170,0.25); border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;");
    auto *bWrap = new QWidget; bWrap->setMinimumWidth(100); bWrap->setMaximumWidth(100);
    auto *bLay  = new QHBoxLayout(bWrap); bLay->setContentsMargins(0,0,0,0);
    bLay->addWidget(badge); bLay->addStretch();
    lay->addWidget(bWrap);

    // Дія
    if (b.status == "active") {
        auto *btn = new QPushButton("Скасувати");
        btn->setCursor(Qt::PointingHandCursor); btn->setFlat(true);
        btn->setStyleSheet(
            "QPushButton { color:#7c5cff; background:transparent; border:none; font-size:13px; font-weight:600; text-align:left; padding:0; }"
            "QPushButton:hover { color:#ef4444; text-decoration:underline; }");
        btn->setMinimumWidth(110);
        const int bid = b.id;
        connect(btn, &QPushButton::clicked, this, [this, bid] { onCancelBooking(bid); });
        lay->addWidget(btn);
    } else {
        auto *dash = new QLabel("—");
        dash->setStyleSheet("color:#52525b; font-size:14px;");
        dash->setMinimumWidth(110);
        lay->addWidget(dash);
    }
    return row;
}

void MainWindow::onNewBookingClicked()
{
    BookingDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    if (dlg.selectedClientId() <= 0 || dlg.selectedPlaceId() <= 0) {
        QMessageBox::warning(this, "Помилка", "Заповніть усі поля.");
        return;
    }
    QString err;
    if (!DatabaseManager::instance().createBooking(dlg.selectedClientId(), dlg.selectedPlaceId(),
                                                    dlg.bookDateTime(), dlg.bookLengthMinutes(), &err)) {
        QMessageBox::warning(this, "Помилка", "Не вдалося створити бронювання.\n\n" + err);
        return;
    }
    LOG_BOOKING(QString("Додано бронювання: клієнт id=%1, місце id=%2, час=%3")
                .arg(dlg.selectedClientId()).arg(dlg.selectedPlaceId()).arg(dlg.bookDateTime()));
    refreshBookings();
}

void MainWindow::onCancelBooking(int bookingId)
{
    if (QMessageBox::question(this, "Скасувати бронювання",
            "Дійсно скасувати це бронювання?",
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) return;
    QString err;
    if (!DatabaseManager::instance().cancelBooking(bookingId, &err)) {
        QMessageBox::warning(this, "Помилка", "Не вдалося скасувати.\n\n" + err);
        return;
    }
    LOG_BOOKING(QString("Скасовано бронювання id=%1").arg(bookingId));
    refreshBookings();
}

// =================== Places ===================

static const int kPlaceGridColumns = 2;

// Маппінг внутрішніх назв тарифів на відображувані
static QString tariffDisplayLabel(const QString &name)
{
    if (name == "basic")  return "Basic";
    if (name == "consol") return "Consol";
    if (name == "pro")    return "Pro";
    if (name == "vip")    return "VIP";
    return name;
}

void MainWindow::refreshPlaces()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    clearLayout(ui->placesGridLayout);
    const QList<PlaceFullInfo> places = dbm.fetchPlacesFullInfo();
    for (int i = 0; i < places.size(); ++i)
        ui->placesGridLayout->addWidget(
            createPlaceCard(places[i]),
            i / kPlaceGridColumns,
            i % kPlaceGridColumns
        );
    // Розтяжка внизу
    ui->placesGridLayout->setRowStretch(
        (places.size() + kPlaceGridColumns - 1) / kPlaceGridColumns, 1);
}

QFrame* MainWindow::createPlaceCard(const PlaceFullInfo &p)
{
    // Статус: якщо є активна сесія — "Зайнято", інакше за places.status
    QString statusText, statusColor;
    if (p.hasActiveSess) {
        statusText  = "Зайнято";
        statusColor = "#ef4444";
    } else if (p.placeStatus == "inactive") {
        statusText  = "Неактивне";
        statusColor = "#71717a";
    } else if (p.placeStatus == "booked") {
        statusText  = "Заброньовано";
        statusColor = "#eab308";
    } else {
        statusText  = "Вільно";
        statusColor = "#22c55e";
    }

    auto *card = new QFrame;
    card->setObjectName("placeCard");
    card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    card->setStyleSheet(QString(
        "QFrame#placeCard { background-color:#161618; border:1px solid #27272a; border-radius:14px; }"
        "QFrame#placeCard QLabel { background:transparent; border:none; }"
        "QFrame#placeCard QPushButton { border-radius:8px; }"
    ));

    auto *outer = new QVBoxLayout(card);
    outer->setContentsMargins(24, 22, 24, 22);
    outer->setSpacing(16);

    // ── Верхній рядок: іконка + назва + бейдж тарифу + статус ──────────────
    auto *topRow = new QHBoxLayout; topRow->setSpacing(14);

    // Іконка монітора
    auto *iconLbl = new QLabel("🖥");
    iconLbl->setStyleSheet("font-size:28px; color:#7c5cff;");
    iconLbl->setFixedWidth(40);
    topRow->addWidget(iconLbl);

    // Назва + бейдж тарифу
    auto *nameCol = new QVBoxLayout; nameCol->setSpacing(6);
    auto *nameLbl = new QLabel(QString("Місце #%1").arg(p.placeNumber));
    nameLbl->setStyleSheet("color:#ffffff; font-size:18px; font-weight:700;");

    auto *badge = new QLabel(tariffDisplayLabel(p.tariffName));
    badge->setAlignment(Qt::AlignCenter);
    badge->setFixedHeight(22);

    QString badgeStyle;
    if (p.tariffName == "vip")
        badgeStyle = "background-color:#7c5cff; color:white;";
    else if (p.tariffName == "pro")
        badgeStyle = "background-color:#2563eb; color:white;";
    else if (p.tariffName == "consol")
        badgeStyle = "background-color:#059669; color:white;";
    else
        badgeStyle = "background-color:#374151; color:#d1d5db;";
    badge->setStyleSheet(badgeStyle +
        " border-radius:6px; padding:2px 10px; font-size:12px; font-weight:600;");
    badge->setMaximumWidth(80);

    nameCol->addWidget(nameLbl);
    nameCol->addWidget(badge, 0, Qt::AlignLeft);
    topRow->addLayout(nameCol);

    topRow->addStretch();

    // Статус (текст)
    auto *statusLbl = new QLabel(statusText);
    statusLbl->setStyleSheet(QString("color:%1; font-size:14px; font-weight:600;").arg(statusColor));
    topRow->addWidget(statusLbl);

    outer->addLayout(topRow);

    // ── Конфігурація заліза ──────────────────────────────────────────────────
    const QVector<QPair<QString,QString>> specs = {
        {"⚙", p.cpu.isEmpty()     ? "—" : p.cpu},
        {"🖥", p.gpu.isEmpty()    ? "—" : p.gpu},
        {"💾", p.ram.isEmpty()    ? "—" : p.ram},
        {"💿", p.storage.isEmpty() ? "—" : p.storage},
    };

    auto *specsGrid = new QGridLayout;
    specsGrid->setVerticalSpacing(10);
    specsGrid->setHorizontalSpacing(24);
    specsGrid->setContentsMargins(0, 0, 0, 0);

    const QStringList specLabels = {"CPU:", "GPU:", "RAM:", "Storage:"};
    for (int i = 0; i < specs.size(); ++i) {
        // Іконка + лейбл
        auto *row = new QHBoxLayout; row->setSpacing(10);
        auto *ico = new QLabel(specs[i].first);
        ico->setStyleSheet("color:#52525b; font-size:16px;");
        ico->setFixedWidth(20);
        auto *lbl = new QLabel(specLabels[i]);
        lbl->setStyleSheet("color:#71717a; font-size:14px;");
        lbl->setFixedWidth(60);
        auto *val = new QLabel(specs[i].second);
        val->setStyleSheet("color:#ffffff; font-size:14px;");
        row->addWidget(ico); row->addWidget(lbl); row->addWidget(val); row->addStretch();
        auto *rowW = new QWidget; rowW->setLayout(row);
        specsGrid->addWidget(rowW, i / 2, i % 2);
    }
    outer->addLayout(specsGrid);

    // ── Роздільник ───────────────────────────────────────────────────────────
    auto *div = new QFrame; div->setFrameShape(QFrame::HLine);
    div->setStyleSheet("background-color:#27272a; max-height:1px; border:none;");
    outer->addWidget(div);

    // ── Кнопки ───────────────────────────────────────────────────────────────
    auto *btnRow = new QHBoxLayout; btnRow->setSpacing(12);

    auto mkBtn = [](const QString &text, bool primary) {
        auto *b = new QPushButton(text);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumHeight(38);
        if (primary) {
            b->setStyleSheet(
                "QPushButton { background-color:#7c5cff; color:#ffffff; border:none; "
                "  border-radius:8px; font-size:13px; font-weight:600; }"
                "QPushButton:hover { background-color:#8b6dff; }"
                "QPushButton:pressed { background-color:#6f4fe6; }");
        } else {
            b->setStyleSheet(
                "QPushButton { background-color:#27272a; color:#ffffff; border:none; "
                "  border-radius:8px; font-size:13px; }"
                "QPushButton:hover { background-color:#3f3f46; }");
        }
        return b;
    };

    auto *editBtn = mkBtn("Редагувати", false);
    const int pid = p.placeId;
    connect(editBtn, &QPushButton::clicked, this, [this, pid] { onEditPlace(pid); });

    auto *deleteBtn = mkBtn("Видалити", false);
    deleteBtn->setStyleSheet(
        "QPushButton { background-color:#27272a; color:#ef4444; border:none; "
        "  border-radius:8px; font-size:13px; }"
        "QPushButton:hover { background-color:#3f1f1f; }");
    connect(deleteBtn, &QPushButton::clicked, this, [this, pid] { onDeletePlace(pid); });

    btnRow->addWidget(editBtn);
    btnRow->addWidget(deleteBtn);
    outer->addLayout(btnRow);

    return card;
}

void MainWindow::onAddPlaceClicked()
{
    PlaceDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    QString err;
    // Спочатку зберігаємо конфіг тарифу
    DatabaseManager::instance().updateTariffConfig(
        dlg.tariffId(), dlg.cpu(), dlg.gpu(), dlg.ram(), dlg.storage());

    if (!DatabaseManager::instance().insertPlace(dlg.placeNumber(), dlg.tariffId(), &err)) {
        QMessageBox::warning(this, "Помилка", err.isEmpty()
            ? "Не вдалося додати місце." : err);
        return;
    }
    LOG_PLACE(QString("Додано місце #%1, тариф id=%2").arg(dlg.placeNumber()).arg(dlg.tariffId()));
    refreshPlaces();
    refreshDashboard();  // оновити схему залу
}

void MainWindow::onEditPlace(int placeId)
{
    // Знайти місце в поточному списку
    const auto places = DatabaseManager::instance().fetchPlacesFullInfo();
    PlaceFullInfo target;
    bool found = false;
    for (const PlaceFullInfo &p : places) {
        if (p.placeId == placeId) { target = p; found = true; break; }
    }
    if (!found) return;

    PlaceDialog dlg(this);
    dlg.setPlace(target);
    if (dlg.exec() != QDialog::Accepted) return;

    QString err;
    // Оновлюємо конфіг тарифу (спільний для всіх місць цього тарифу)
    DatabaseManager::instance().updateTariffConfig(
        dlg.tariffId(), dlg.cpu(), dlg.gpu(), dlg.ram(), dlg.storage());

    if (!DatabaseManager::instance().updatePlace(
            placeId, dlg.placeNumber(), dlg.tariffId(), dlg.placeStatus(), &err)) {
        QMessageBox::warning(this, "Помилка", err.isEmpty()
            ? "Не вдалося зберегти зміни." : err);
        return;
    }
    refreshPlaces();
    refreshDashboard();
}

void MainWindow::onDeletePlace(int placeId)
{
    // Кастомний діалог підтвердження з кнопкою "Підтверджую"
    QMessageBox confirm(this);
    confirm.setWindowTitle("Видалення місця");
    confirm.setText("Ви впевнені що хочете видалити це місце?\nЦю дію неможливо скасувати.");
    confirm.setIcon(QMessageBox::Warning);
    auto *confirmBtn = confirm.addButton("Підтверджую", QMessageBox::AcceptRole);
    confirm.addButton("Скасувати", QMessageBox::RejectRole);
    confirm.setDefaultButton(confirmBtn);
    confirm.exec();
    if (confirm.clickedButton() != confirmBtn) return;

    QString err;
    if (!DatabaseManager::instance().deletePlace(placeId, &err)) {
        QMessageBox::warning(this, "Неможливо видалити", err);
        return;
    }
    LOG_PLACE(QString("Видалено місце id=%1").arg(placeId));
    refreshPlaces();
    refreshDashboard();
}

// =================== Tariffs ===================

static const int kTariffGridColumns = 2;

// Іконки для типів тарифів
static QString tariffIcon(const QString &name)
{
    if (name == "vip")    return "☆";
    if (name == "pro")    return "◈";
    if (name == "consol") return "⊡";
    return "◇";
}

// Колір фону іконки
static QString tariffIconBg(const QString &name)
{
    if (name == "vip")    return "#7c5cff";
    if (name == "pro")    return "#2563eb";
    if (name == "consol") return "#059669";
    return "#374151";
}

void MainWindow::refreshTariffs()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    clearLayout(ui->tariffsGridLayout);
    const QList<TariffInfo> tariffs = dbm.fetchTariffs();
    for (int i = 0; i < tariffs.size(); ++i)
        ui->tariffsGridLayout->addWidget(
            createTariffCard(tariffs[i]),
            i / kTariffGridColumns,
            i % kTariffGridColumns
        );
    ui->tariffsGridLayout->setRowStretch(
        (tariffs.size() + kTariffGridColumns - 1) / kTariffGridColumns, 1);
}

QFrame* MainWindow::createTariffCard(const TariffInfo &t)
{
    // VIP отримує фіолетову рамку
    const bool isVip    = (t.name == "vip");
    const QString border = isVip ? "#7c5cff" : "#27272a";

    auto *card = new QFrame;
    card->setObjectName("tariffCard");
    card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    card->setStyleSheet(QString(
        "QFrame#tariffCard { background-color:#161618; border:1px solid %1; border-radius:14px; }"
        "QFrame#tariffCard QLabel { background:transparent; border:none; }"
        "QFrame#tariffCard QPushButton { border-radius:8px; }"
    ).arg(border));

    auto *outer = new QVBoxLayout(card);
    outer->setContentsMargins(28, 24, 28, 24);
    outer->setSpacing(0);

    // ── Верхній рядок: іконка + назва (+ "Преміум" для VIP) ─────────────────
    auto *topRow = new QHBoxLayout; topRow->setSpacing(16);

    // Іконка в кольоровому квадраті
    auto *iconBox = new QFrame;
    iconBox->setFixedSize(52, 52);
    iconBox->setStyleSheet(QString(
        "QFrame { background-color:%1; border-radius:12px; }").arg(tariffIconBg(t.name)));
    auto *iconLay = new QHBoxLayout(iconBox);
    iconLay->setContentsMargins(0,0,0,0);
    auto *iconLbl = new QLabel(tariffIcon(t.name));
    iconLbl->setAlignment(Qt::AlignCenter);
    iconLbl->setStyleSheet("color:#ffffff; font-size:22px; background:transparent;");
    iconLay->addWidget(iconLbl);
    topRow->addWidget(iconBox);

    // Назва + бейдж "Преміум" для VIP
    auto *nameCol = new QVBoxLayout; nameCol->setSpacing(4);
    auto *nameLbl = new QLabel(t.displayName.isEmpty() ? t.name : t.displayName);
    nameLbl->setStyleSheet("color:#ffffff; font-size:22px; font-weight:700;");
    nameCol->addWidget(nameLbl);
    if (isVip) {
        auto *premLbl = new QLabel("Преміум");
        premLbl->setStyleSheet("color:#7c5cff; font-size:13px; font-weight:600;");
        nameCol->addWidget(premLbl);
    }
    topRow->addLayout(nameCol);
    topRow->addStretch();
    outer->addLayout(topRow);
    outer->addSpacing(12);

    // Кількість місць
    auto *countLbl = new QLabel(QString("Місць цього тарифу: %1").arg(t.placesCount));
    countLbl->setStyleSheet("color:#71717a; font-size:13px;");
    outer->addWidget(countLbl);
    outer->addSpacing(20);

    // ── Ціна ──────────────────────────────────────────────────────────────────
    auto *priceRow = new QHBoxLayout; priceRow->setSpacing(6);
    auto *currLbl = new QLabel("₴");
    currLbl->setStyleSheet("color:#71717a; font-size:18px;");
    auto *priceLbl = new QLabel(QString::number(t.price, 'f', 0));
    priceLbl->setStyleSheet("color:#ffffff; font-size:40px; font-weight:700;");
    auto *unitLbl = new QLabel("грн/год");
    unitLbl->setStyleSheet("color:#71717a; font-size:14px; padding-top:14px;");
    priceRow->addWidget(currLbl, 0, Qt::AlignBottom);
    priceRow->addWidget(priceLbl);
    priceRow->addWidget(unitLbl, 0, Qt::AlignBottom);
    priceRow->addStretch();
    outer->addLayout(priceRow);
    outer->addSpacing(24);

    // ── Роздільник ───────────────────────────────────────────────────────────
    auto *div = new QFrame; div->setFrameShape(QFrame::HLine);
    div->setStyleSheet("background-color:#27272a; max-height:1px; border:none;");
    outer->addWidget(div);
    outer->addSpacing(20);

    // ── Характеристики ───────────────────────────────────────────────────────
    auto *featLayout = new QVBoxLayout; featLayout->setSpacing(10);
    for (const QString &f : t.features) {
        auto *row = new QHBoxLayout; row->setSpacing(10);
        auto *dot = new QLabel("●");
        dot->setStyleSheet("color:#52525b; font-size:10px;");
        dot->setFixedWidth(16);
        auto *fl = new QLabel(f);
        fl->setStyleSheet("color:#d1d5db; font-size:14px;");
        row->addWidget(dot, 0, Qt::AlignTop);
        row->addWidget(fl);
        row->addStretch();
        auto *rowW = new QWidget; rowW->setLayout(row);
        featLayout->addWidget(rowW);
    }
    outer->addLayout(featLayout);
    outer->addSpacing(24);

    // ── Кнопки ───────────────────────────────────────────────────────────────
    auto *btnRow = new QHBoxLayout; btnRow->setSpacing(12);

    auto mkBtn = [](const QString &text, bool danger) {
        auto *b = new QPushButton(text);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumHeight(40);
        if (danger) {
            b->setStyleSheet(
                "QPushButton { background-color:#27272a; color:#ef4444; border:none;"
                "  border-radius:8px; font-size:13px; }"
                "QPushButton:hover { background-color:#3f1f1f; }");
        } else {
            b->setStyleSheet(
                "QPushButton { background-color:#27272a; color:#ffffff; border:none;"
                "  border-radius:8px; font-size:13px; }"
                "QPushButton:hover { background-color:#3f3f46; }");
        }
        return b;
    };

    auto *editBtn   = mkBtn("Редагувати", false);
    auto *deleteBtn = mkBtn("Видалити",   true);

    const int tid = t.id;
    connect(editBtn,   &QPushButton::clicked, this, [this, tid] { onEditTariff(tid);   });
    connect(deleteBtn, &QPushButton::clicked, this, [this, tid] { onDeleteTariff(tid); });

    btnRow->addWidget(editBtn);
    btnRow->addWidget(deleteBtn);
    outer->addLayout(btnRow);

    return card;
}

void MainWindow::onAddTariffClicked()
{
    TarifDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    if (dlg.keyName().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Внутрішній ключ не може бути порожнім.");
        return;
    }

    QString err;
    if (!DatabaseManager::instance().insertTariff(
            dlg.keyName(), dlg.displayName(), dlg.price(), dlg.features(), &err)) {
        QMessageBox::warning(this, "Помилка", err.isEmpty()
            ? "Не вдалося додати тариф." : err);
        return;
    }
    refreshTariffs();
}

void MainWindow::onEditTariff(int tariffId)
{
    const auto tariffs = DatabaseManager::instance().fetchTariffs();
    TariffInfo target; bool found = false;
    for (const TariffInfo &t : tariffs)
        if (t.id == tariffId) { target = t; found = true; break; }
    if (!found) return;

    TarifDialog dlg(this);
    dlg.setTariff(target);
    if (dlg.exec() != QDialog::Accepted) return;

    QString err;
    if (!DatabaseManager::instance().updateTariff(
            tariffId, dlg.displayName(), dlg.price(), dlg.features(), &err)) {
        QMessageBox::warning(this, "Помилка", err.isEmpty()
            ? "Не вдалося зберегти зміни." : err);
        return;
    }
    refreshTariffs();
    refreshPlaces();   // оновити картки місць (ціна тарифу могла змінитись)
}

void MainWindow::onDeleteTariff(int tariffId)
{
    // Перевірка на місця — показуємо попередження ПЕРЕД діалогом підтвердження
    QString err;
    // Пробуємо видалити — якщо є місця, БД поверне помилку
    // Але спочатку показуємо підтвердження
    QMessageBox confirm(this);
    confirm.setWindowTitle("Видалення тарифу");
    confirm.setText("Ви впевнені що хочете видалити цей тариф?\nЦю дію неможливо скасувати.");
    confirm.setIcon(QMessageBox::Warning);
    auto *confirmBtn = confirm.addButton("Підтверджую", QMessageBox::AcceptRole);
    confirm.addButton("Скасувати",    QMessageBox::RejectRole);
    confirm.setDefaultButton(confirmBtn);
    confirm.exec();
    if (confirm.clickedButton() != confirmBtn) return;

    if (!DatabaseManager::instance().deleteTariff(tariffId, &err)) {
        QMessageBox::warning(this, "Неможливо видалити", err);
        return;
    }
    LOG_TARIFF(QString("Видалено тариф id=%1").arg(tariffId));
    refreshTariffs();
}

// =================== Report ===================

QString MainWindow::activePeriod() const
{
    if (ui->reportPeriodWeek ->isChecked()) return "week";
    if (ui->reportPeriodMonth->isChecked()) return "month";
    if (ui->reportPeriodAll  ->isChecked()) return "all";
    return "day";
}

void MainWindow::refreshReport()
{
    auto &dbm = DatabaseManager::instance();
    if (!dbm.isOpen()) return;

    const QString period = activePeriod();

    // ── Фінансові картки ────────────────────────────────────────────────────
    const double revenue = dbm.reportRevenue(period);
    const int    sessions= dbm.reportSessionsCount(period);
    const double avg     = dbm.reportAvgCheck(period);
    const int    clients = dbm.reportClientsCount(period);

    ui->repRevValueLabel    ->setText(QString::number(revenue, 'f', 0) + " ₴");
    ui->repSessValueLabel   ->setText(QString::number(sessions));
    ui->repAvgValueLabel    ->setText(sessions > 0
                                       ? QString::number(avg, 'f', 0) + " ₴" : "—");
    ui->repClientsValueLabel->setText(QString::number(clients));

    // ── Бар-чарт — малюємо через paintEvent на кастомному QWidget ───────────
    // Зберігаємо дані в property, перемальовуємо
    const auto dailyData = dbm.reportDailyRevenue(14);
    // Передаємо дані у вигляді QVariantList через property
    QVariantList values, labels;
    for (const auto &p : dailyData) {
        values  << p.second;
        labels  << p.first.right(5);  // "MM-DD"
    }
    ui->reportBarChart->setProperty("chartValues", values);
    ui->reportBarChart->setProperty("chartLabels", labels);
    ui->reportBarChart->update();

    // ── Топ-5 клієнтів ───────────────────────────────────────────────────────
    clearLayout(ui->reportTopLayout);
    const auto topClients = dbm.reportTopClients(period);
    if (topClients.isEmpty()) {
        auto *empty = new QLabel("Немає даних за обраний період");
        empty->setStyleSheet("color:#52525b; font-size:13px; padding:8px 0;");
        ui->reportTopLayout->addWidget(empty);
    }
    for (int i = 0; i < topClients.size(); ++i) {
        const auto &c = topClients[i];
        auto *row = new QFrame;
        row->setStyleSheet("QFrame { background:transparent; border:none; border-bottom:1px solid #1f1f1f; }");
        auto *lay = new QHBoxLayout(row);
        lay->setContentsMargins(0, 8, 0, 8);
        lay->setSpacing(10);

        // Номер місця у рейтингу
        auto *rankLbl = new QLabel(QString::number(i + 1));
        rankLbl->setFixedWidth(20);
        rankLbl->setStyleSheet("color:#52525b; font-size:13px; font-weight:600;");

        auto *nameLbl = new QLabel(c.fullName.isEmpty() ? "—" : c.fullName);
        nameLbl->setStyleSheet("color:#ffffff; font-size:13px;");

        auto *sessLbl = new QLabel(QString::number(c.sessionsCount) + " сес.");
        sessLbl->setStyleSheet("color:#71717a; font-size:12px;");
        sessLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

        auto *spentLbl = new QLabel(QString::number(c.totalSpent, 'f', 0) + " ₴");
        spentLbl->setStyleSheet("color:#22c55e; font-size:13px; font-weight:600;");
        spentLbl->setFixedWidth(80);
        spentLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

        lay->addWidget(rankLbl);
        lay->addWidget(nameLbl);
        lay->addStretch();
        lay->addWidget(sessLbl);
        lay->addWidget(spentLbl);
        ui->reportTopLayout->addWidget(row);
    }
    ui->reportTopLayout->addStretch();

    // ── Статистика місць ──────────────────────────────────────────────────────
    clearLayout(ui->reportPlacesLayout);
    const auto placeStats = dbm.reportPlaceStats(period);

    // Заголовок таблиці
    auto *hdr = new QFrame;
    hdr->setStyleSheet("QFrame { background:transparent; border:none; border-bottom:1px solid #27272a; }");
    auto *hdrLay = new QHBoxLayout(hdr);
    hdrLay->setContentsMargins(0, 4, 0, 8);
    auto mkHdr = [](const QString &t, int w) {
        auto *l = new QLabel(t);
        l->setStyleSheet("color:#71717a; font-size:11px; font-weight:600; letter-spacing:1px;");
        if (w > 0) l->setFixedWidth(w); else l->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        return l;
    };
    hdrLay->addWidget(mkHdr("МІСЦЕ", 60));
    hdrLay->addWidget(mkHdr("ТАРИФ", 0));
    hdrLay->addWidget(mkHdr("СЕСІЙ", 60));
    hdrLay->addWidget(mkHdr("ДОХІД", 90));
    ui->reportPlacesLayout->addWidget(hdr);

    if (placeStats.isEmpty()) {
        auto *empty = new QLabel("Немає даних");
        empty->setStyleSheet("color:#52525b; font-size:13px; padding:8px 0;");
        ui->reportPlacesLayout->addWidget(empty);
    }
    for (const auto &ps : placeStats) {
        auto *row = new QFrame;
        row->setStyleSheet("QFrame { background:transparent; border:none; border-bottom:1px solid #1f1f1f; }");
        auto *lay = new QHBoxLayout(row);
        lay->setContentsMargins(0, 7, 0, 7);
        auto mkCell = [](const QString &t, int w, const QString &css) {
            auto *l = new QLabel(t);
            l->setStyleSheet(css);
            if (w > 0) l->setFixedWidth(w);
            else l->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            return l;
        };
        const QString wh = "color:#ffffff; font-size:13px;";
        lay->addWidget(mkCell(QString("#%1").arg(ps.placeNumber),         60,  wh));
        lay->addWidget(mkCell(ps.tariffName,                               0,   "color:#a1a1aa; font-size:13px;"));
        lay->addWidget(mkCell(QString::number(ps.sessionsCount),           60,  wh));
        lay->addWidget(mkCell(QString::number(ps.totalRevenue, 'f', 0) + " ₴", 90, "color:#22c55e; font-size:13px; font-weight:600;"));
        ui->reportPlacesLayout->addWidget(row);
    }
    ui->reportPlacesLayout->addStretch();

    // ── Логи ──────────────────────────────────────────────────────────────────
    clearLayout(ui->reportLogsLayout);
    const QStringList logs = Logger::instance().readLast(30);
    if (logs.isEmpty()) {
        auto *empty = new QLabel("Лог порожній");
        empty->setStyleSheet("color:#52525b; font-size:13px; padding:8px 0;");
        ui->reportLogsLayout->addWidget(empty);
    }
    for (const QString &line : logs) {
        // Формат: [DD.MM.YYYY HH:MM:SS] [Категорія] Деталі
        auto *lbl = new QLabel(line);
        lbl->setWordWrap(true);
        lbl->setTextInteractionFlags(Qt::TextSelectableByMouse);

        QString color = "#a1a1aa";
        if (line.contains("[Сесія]"))       color = "#22c55e";
        else if (line.contains("[Клієнт]")) color = "#7c5cff";
        else if (line.contains("[Броню"))   color = "#eab308";
        else if (line.contains("[Місце]"))  color = "#3b82f6";
        else if (line.contains("[Тариф]"))  color = "#f97316";

        lbl->setStyleSheet(QString("color:%1; font-size:12px; padding:4px 0;"
                                   "border-bottom:1px solid #1f1f1f;").arg(color));
        ui->reportLogsLayout->addWidget(lbl);
    }
    ui->reportLogsLayout->addStretch();
}

void MainWindow::onReportPeriodChanged()
{
    refreshReport();
}