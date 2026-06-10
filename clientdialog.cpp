#include "clientdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QDoubleValidator>
#include <QLocale>

ClientDialog::ClientDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Додати клієнта");
    setModal(true);
    setMinimumWidth(540);

    // ===== Стилі (під вашу палітру) =====
    setStyleSheet(R"(
        QDialog { background-color: #0a0a0a; }
        QLabel#dialogTitle {
            color: #ffffff; font-size: 22px; font-weight: 700;
            padding-bottom: 6px;
        }
        QLabel[role="fieldLabel"] {
            color: #ffffff; font-size: 13px; font-weight: 600;
        }
        QLineEdit, QComboBox {
            background-color: #18181b;
            color: #fafafa;
            border: 1px solid #27272a;
            border-radius: 8px;
            padding: 10px 14px;
            font-size: 14px;
            min-height: 22px;
        }
        QLineEdit:focus, QComboBox:focus { border: 1px solid #7c5cff; }
        QComboBox::drop-down { border: none; width: 28px; }
        QComboBox::down-arrow {
            image: none;
            width: 0px; height: 0px;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 6px solid #a1a1aa;
            margin-right: 12px;
        }
        QComboBox QAbstractItemView {
            background-color: #18181b;
            color: #fafafa;
            border: 1px solid #27272a;
            selection-background-color: #7c5cff;
            outline: 0;
        }
        QPushButton#cancelBtn {
            background-color: #27272a; color: #ffffff;
            border: none; border-radius: 8px;
            padding: 12px 0px; font-size: 14px;
        }
        QPushButton#cancelBtn:hover  { background-color: #3f3f46; }
        QPushButton#saveBtn {
            background-color: #7c5cff; color: #ffffff;
            border: none; border-radius: 8px;
            padding: 12px 0px; font-size: 14px; font-weight: 600;
        }
        QPushButton#saveBtn:hover    { background-color: #8b6dff; }
        QPushButton#saveBtn:pressed  { background-color: #6f4fe6; }
    )");

    // Картка-обгортка з рамкою
    auto *card = new QFrame(this);
    card->setObjectName("dialogCard");
    card->setStyleSheet(
        "QFrame#dialogCard { background-color: #161618;"
        "  border: 1px solid #27272a; border-radius: 14px; }"
    );

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(20, 20, 20, 20);
    root->addWidget(card);

    auto *form = new QVBoxLayout(card);
    form->setContentsMargins(28, 24, 28, 24);
    form->setSpacing(14);

    auto *title = new QLabel("Додати клієнта", card);
    title->setObjectName("dialogTitle");
    form->addWidget(title);

    // Допоміжна лямбда для створення поля з підписом
    auto addField = [&](const QString &label, QLineEdit *edit, const QString &placeholder) {
        auto *l = new QLabel(label, card);
        l->setProperty("role", "fieldLabel");
        edit->setPlaceholderText(placeholder);
        form->addWidget(l);
        form->addWidget(edit);
    };

    firstNameEdit = new QLineEdit(card);
    lastNameEdit  = new QLineEdit(card);
    nicknameEdit  = new QLineEdit(card);
    phoneEdit     = new QLineEdit(card);
    emailEdit     = new QLineEdit(card);
    balanceEdit   = new QLineEdit(card);

    addField("Ім'я",      firstNameEdit, "Введіть Ім'я");
    addField("Прізвище",  lastNameEdit,  "Введіть Прізвище");
    addField("Нікнейм",   nicknameEdit,  "Введіть Нікнейм");
    addField("Телефон",   phoneEdit,     "+380956969679");
    addField("Email",     emailEdit,     "Email@example.com");
    addField("Початковий баланс", balanceEdit, "0");

    // Валідатор для балансу — додатні дробові числа
    auto *validator = new QDoubleValidator(0.0, 1'000'000.0, 2, this);
    validator->setNotation(QDoubleValidator::StandardNotation);
    QLocale loc(QLocale::C);
    loc.setNumberOptions(QLocale::RejectGroupSeparator);
    validator->setLocale(loc);
    balanceEdit->setValidator(validator);

    // Статус
    auto *statusLabel = new QLabel("Статус", card);
    statusLabel->setProperty("role", "fieldLabel");
    statusCombo = new QComboBox(card);
    statusCombo->addItem("Активний",   "active");
    statusCombo->addItem("Неактивний", "inactive");
    form->addWidget(statusLabel);
    form->addWidget(statusCombo);

    // Кнопки
    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(14);
    btnRow->setContentsMargins(0, 14, 0, 0);

    auto *cancelBtn = new QPushButton("Скасувати", card);
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setMinimumHeight(44);

    auto *saveBtn = new QPushButton("Зберегти", card);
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

void ClientDialog::setClient(const ClientInfo &c)
{
    editingId = c.id;
    setWindowTitle("Редагувати клієнта");

    // оновимо заголовок всередині картки
    if (auto *title = findChild<QLabel*>("dialogTitle"))
        title->setText("Редагувати клієнта");

    firstNameEdit->setText(c.firstName);
    lastNameEdit ->setText(c.lastName);
    nicknameEdit ->setText(c.nickname);
    phoneEdit    ->setText(c.phone);
    emailEdit    ->setText(c.email);
    balanceEdit  ->setText(QString::number(c.balance, 'f', 2));

    const int idx = statusCombo->findData(c.status.isEmpty() ? "active" : c.status);
    statusCombo->setCurrentIndex(idx < 0 ? 0 : idx);
}

ClientInfo ClientDialog::client() const
{
    ClientInfo c;
    c.id        = editingId;
    c.firstName = firstNameEdit->text();
    c.lastName  = lastNameEdit ->text();
    c.nickname  = nicknameEdit ->text();
    c.phone     = phoneEdit    ->text();
    c.email     = emailEdit    ->text();

    // Парсимо баланс. Підтримуємо і "100.50" і "100,50".
    QString balText = balanceEdit->text().trimmed().replace(',', '.');
    c.balance = balText.isEmpty() ? 0.0 : balText.toDouble();

    c.status = statusCombo->currentData().toString();
    return c;
}
