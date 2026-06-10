#include "sessiondialog.h"
#include "databasemanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QFrame>

SessionDialog::SessionDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Нова сесія");
    setModal(true);
    setMinimumWidth(520);

    setStyleSheet(R"(
        QDialog { background-color: #0a0a0a; }
        QLabel#dialogTitle { color: #ffffff; font-size: 22px; font-weight: 700; padding-bottom: 6px; }
        QLabel[role="fieldLabel"] { color: #ffffff; font-size: 13px; font-weight: 600; }
        QLabel#tariffInfo { color: #a1a1aa; font-size: 13px; padding: 4px 0; }
        QComboBox {
            background-color: #18181b; color: #fafafa; border: 1px solid #27272a;
            border-radius: 8px; padding: 10px 14px; font-size: 14px; min-height: 22px;
        }
        QComboBox:focus { border: 1px solid #7c5cff; }
        QComboBox::drop-down { border: none; width: 28px; }
        QComboBox::down-arrow {
            image: none; width: 0px; height: 0px;
            border-left: 5px solid transparent; border-right: 5px solid transparent;
            border-top: 6px solid #a1a1aa; margin-right: 12px;
        }
        QComboBox QAbstractItemView {
            background-color: #18181b; color: #fafafa; border: 1px solid #27272a;
            selection-background-color: #7c5cff; outline: 0;
        }
        QPushButton#cancelBtn { background-color: #27272a; color: #ffffff; border: none;
                                border-radius: 8px; padding: 12px 0; font-size: 14px; }
        QPushButton#cancelBtn:hover { background-color: #3f3f46; }
        QPushButton#saveBtn { background-color: #7c5cff; color: #ffffff; border: none;
                              border-radius: 8px; padding: 12px 0; font-size: 14px; font-weight: 600; }
        QPushButton#saveBtn:hover    { background-color: #8b6dff; }
        QPushButton#saveBtn:pressed  { background-color: #6f4fe6; }
    )");

    auto *card = new QFrame(this);
    card->setObjectName("dialogCard");
    card->setStyleSheet("QFrame#dialogCard { background-color: #161618;"
                        "  border: 1px solid #27272a; border-radius: 14px; }");
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(20, 20, 20, 20);
    root->addWidget(card);

    auto *form = new QVBoxLayout(card);
    form->setContentsMargins(28, 24, 28, 24);
    form->setSpacing(12);

    auto *title = new QLabel("Нова сесія", card);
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
        const QString fullName = QString("%1 %2").arg(c.firstName, c.lastName).trimmed();
        const QString display  = QString("%1 (@%2)").arg(fullName.isEmpty() ? "—" : fullName,
                                                          c.nickname.isEmpty() ? "—" : c.nickname);
        clientCombo->addItem(display, c.id);
    }
    if (clients.isEmpty()) clientCombo->addItem("(спочатку додайте клієнтів)", -1);
    form->addWidget(clientCombo);

    // --- Місце ---
    addLabel("Місце");
    placeCombo = new QComboBox(card);
    const auto places = DatabaseManager::instance().fetchPlacesForCombo();
    for (const PlaceForCombo &p : places) {
        const QString suffix = p.isFree ? "" : "  (зайняте)";
        const QString text = QString("Місце #%1 — %2%3").arg(p.placeNumber).arg(p.tariffName).arg(suffix);
        placeCombo->addItem(text, p.placeId);
        // Зберігаємо tariff_id та tariff_price у даних (зайняті місця залишаються вибираними,
        // але при спробі створити сесію БД поверне помилку)
        placeCombo->setItemData(placeCombo->count() - 1, p.tariffId,    Qt::UserRole + 1);
        placeCombo->setItemData(placeCombo->count() - 1, p.tariffPrice, Qt::UserRole + 2);
        placeCombo->setItemData(placeCombo->count() - 1, p.tariffName,  Qt::UserRole + 3);
        placeCombo->setItemData(placeCombo->count() - 1, p.isFree,      Qt::UserRole + 4);
    }
    form->addWidget(placeCombo);

    // Інформація про тариф
    tariffInfo = new QLabel("", card);
    tariffInfo->setObjectName("tariffInfo");
    form->addWidget(tariffInfo);

    connect(placeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SessionDialog::onPlaceChanged);
    onPlaceChanged(placeCombo->currentIndex());

    // --- Тип акаунта ---
    addLabel("Тип акаунта");
    accountCombo = new QComboBox(card);
    accountCombo->addItem("Клубний (club)", "club");
    accountCombo->addItem("Власний (own)",  "own");
    form->addWidget(accountCombo);

    // --- Кнопки ---
    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(14);
    btnRow->setContentsMargins(0, 14, 0, 0);

    auto *cancelBtn = new QPushButton("Скасувати", card);
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setMinimumHeight(44);

    auto *saveBtn = new QPushButton("Розпочати сесію", card);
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

void SessionDialog::onPlaceChanged(int /*index*/)
{
    if (!placeCombo || placeCombo->currentIndex() < 0) return;
    const QString tariffName = placeCombo->currentData(Qt::UserRole + 3).toString();
    const double  price      = placeCombo->currentData(Qt::UserRole + 2).toDouble();
    const bool    isFree     = placeCombo->currentData(Qt::UserRole + 4).toBool();
    QString text = QString("Тариф: %1 — %2 ₴/год").arg(tariffName).arg(QString::number(price, 'f', 2));
    if (!isFree) text += "    ⚠ Це місце зайняте";
    tariffInfo->setText(text);
    tariffInfo->setStyleSheet(isFree
        ? "color:#a1a1aa; font-size:13px;"
        : "color:#ef4444; font-size:13px;");
}

int SessionDialog::selectedClientId() const {
    return clientCombo ? clientCombo->currentData().toInt() : -1;
}
int SessionDialog::selectedPlaceId() const {
    return placeCombo ? placeCombo->currentData().toInt() : -1;
}
int SessionDialog::selectedTariffId() const {
    if (!placeCombo) return -1;
    return placeCombo->currentData(Qt::UserRole + 1).toInt();
}
QString SessionDialog::selectedGameAccount() const {
    return accountCombo ? accountCombo->currentData().toString() : "club";
}
