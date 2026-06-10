#include "bookingdialog.h"
#include "databasemanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QFrame>
#include <QDate>
#include <QTime>

static const QString kFieldStyle =
    "color: #ffffff; font-size: 13px; font-weight: 600;";

static const QString kInputStyle =
    "background-color: #18181b; color: #fafafa; border: 1px solid #27272a;"
    "border-radius: 8px; padding: 10px 14px; font-size: 14px; min-height: 22px;";

static const QString kInputFocusStyle = kInputStyle +
    " border: 1px solid #7c5cff;";

BookingDialog::BookingDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Нове бронювання");
    setModal(true);
    setMinimumWidth(520);

    setStyleSheet(R"(
        QDialog { background-color: #0a0a0a; }
        QLabel#dialogTitle { color:#ffffff; font-size:22px; font-weight:700; padding-bottom:6px; }
        QLabel[role="fieldLabel"] { color:#ffffff; font-size:13px; font-weight:600; }
        QComboBox, QDateEdit, QTimeEdit, QSpinBox {
            background-color:#18181b; color:#fafafa; border:1px solid #27272a;
            border-radius:8px; padding:10px 14px; font-size:14px; min-height:22px;
        }
        QComboBox:focus, QDateEdit:focus, QTimeEdit:focus, QSpinBox:focus { border:1px solid #7c5cff; }
        QComboBox::drop-down, QDateEdit::drop-down { border:none; width:28px; }
        QComboBox::down-arrow {
            image:none; width:0px; height:0px;
            border-left:5px solid transparent; border-right:5px solid transparent;
            border-top:6px solid #a1a1aa; margin-right:12px;
        }
        QDateEdit::up-button, QDateEdit::down-button,
        QTimeEdit::up-button, QTimeEdit::down-button,
        QSpinBox::up-button, QSpinBox::down-button { width:20px; }
        QComboBox QAbstractItemView {
            background-color:#18181b; color:#fafafa; border:1px solid #27272a;
            selection-background-color:#7c5cff; outline:0;
        }
        QPushButton#cancelBtn { background-color:#27272a; color:#ffffff; border:none;
                                border-radius:8px; padding:12px 0; font-size:14px; }
        QPushButton#cancelBtn:hover { background-color:#3f3f46; }
        QPushButton#saveBtn { background-color:#7c5cff; color:#ffffff; border:none;
                              border-radius:8px; padding:12px 0; font-size:14px; font-weight:600; }
        QPushButton#saveBtn:hover   { background-color:#8b6dff; }
        QPushButton#saveBtn:pressed { background-color:#6f4fe6; }
    )");

    auto *card = new QFrame(this);
    card->setObjectName("dialogCard");
    card->setStyleSheet("QFrame#dialogCard { background-color:#161618;"
                        "  border:1px solid #27272a; border-radius:14px; }");
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(20, 20, 20, 20);
    root->addWidget(card);

    auto *form = new QVBoxLayout(card);
    form->setContentsMargins(28, 24, 28, 24);
    form->setSpacing(12);

    auto *title = new QLabel("Нове бронювання", card);
    title->setObjectName("dialogTitle");
    form->addWidget(title);

    auto addLabel = [&](const QString &text) {
        auto *l = new QLabel(text, card);
        l->setProperty("role", "fieldLabel");
        form->addWidget(l);
    };

    // --- Клієнт ---
    addLabel("Клієнт");
    clientCombo = new QComboBox(card);
    const auto clients = DatabaseManager::instance().fetchClients();
    for (const ClientInfo &c : clients) {
        const QString name = QString("%1 %2").arg(c.firstName, c.lastName).trimmed();
        const QString nick = c.nickname.isEmpty() ? "" : QString(" (@%1)").arg(c.nickname);
        clientCombo->addItem((name.isEmpty() ? "—" : name) + nick, c.id);
    }
    if (clients.isEmpty()) clientCombo->addItem("(спочатку додайте клієнтів)", -1);
    form->addWidget(clientCombo);

    // --- Місце ---
    addLabel("Місце");
    placeCombo = new QComboBox(card);
    const auto places = DatabaseManager::instance().fetchPlacesForCombo();
    for (const PlaceForCombo &p : places) {
        const QString suffix = p.isFree ? "" : "  (зайняте)";
        placeCombo->addItem(
            QString("Місце #%1 — %2 (%3 ₴/год)%4")
                .arg(p.placeNumber).arg(p.tariffName)
                .arg(QString::number(p.tariffPrice, 'f', 0)).arg(suffix),
            p.placeId
        );
    }
    if (places.isEmpty()) placeCombo->addItem("(немає доступних місць)", -1);
    form->addWidget(placeCombo);

    // --- Дата і час у одному рядку ---
    addLabel("Дата та час початку");
    auto *dtRow = new QHBoxLayout;
    dtRow->setSpacing(12);

    dateEdit = new QDateEdit(card);
    dateEdit->setDate(QDate::currentDate());
    dateEdit->setDisplayFormat("dd.MM.yyyy");
    dateEdit->setCalendarPopup(true);
    dateEdit->setMinimumDate(QDate::currentDate());
    dtRow->addWidget(dateEdit, 2);

    timeEdit = new QTimeEdit(card);
    timeEdit->setTime(QTime::currentTime().addSecs(3600));  // +1 год від зараз
    timeEdit->setDisplayFormat("HH:mm");
    dtRow->addWidget(timeEdit, 1);
    form->addLayout(dtRow);

    // --- Тривалість (годин) ---
    addLabel("Тривалість (годин)");
    hoursSpin = new QSpinBox(card);
    hoursSpin->setRange(1, 24);
    hoursSpin->setValue(1);
    hoursSpin->setSuffix("  год");
    form->addWidget(hoursSpin);

    // --- Кнопки ---
    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(14);
    btnRow->setContentsMargins(0, 14, 0, 0);

    auto *cancelBtn = new QPushButton("Скасувати", card);
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setMinimumHeight(44);

    auto *saveBtn = new QPushButton("Зберегти бронювання", card);
    saveBtn->setObjectName("saveBtn");
    saveBtn->setCursor(Qt::PointingHandCursor);
    saveBtn->setMinimumHeight(44);
    saveBtn->setDefault(true);

    btnRow->addWidget(cancelBtn);
    btnRow->addWidget(saveBtn);
    form->addLayout(btnRow);

    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(saveBtn,   &QPushButton::clicked, this, &QDialog::accept);
}

int BookingDialog::selectedClientId() const {
    return clientCombo ? clientCombo->currentData().toInt() : -1;
}
int BookingDialog::selectedPlaceId() const {
    return placeCombo ? placeCombo->currentData().toInt() : -1;
}
QString BookingDialog::bookDateTime() const {
    if (!dateEdit || !timeEdit) return {};
    return dateEdit->date().toString("yyyy-MM-dd") + " "
         + timeEdit->time().toString("HH:mm") + ":00";
}
int BookingDialog::bookLengthMinutes() const {
    return hoursSpin ? hoursSpin->value() * 60 : 60;
}
