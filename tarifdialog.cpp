#include "tarifdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>

TarifDialog::TarifDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Додати тариф");
    setModal(true);
    setMinimumWidth(540);

    setStyleSheet(R"(
        QDialog { background-color: #0a0a0a; }
        QLabel#dialogTitle { color:#ffffff; font-size:22px; font-weight:700; padding-bottom:6px; }
        QLabel[role="fieldLabel"] { color:#ffffff; font-size:13px; font-weight:600; }
        QLabel#keyHint { color:#52525b; font-size:12px; font-style:italic; }
        QLineEdit, QDoubleSpinBox {
            background-color:#18181b; color:#fafafa; border:1px solid #27272a;
            border-radius:8px; padding:10px 14px; font-size:14px; min-height:22px;
        }
        QLineEdit:focus, QDoubleSpinBox:focus { border:1px solid #7c5cff; }
        QDoubleSpinBox::up-button, QDoubleSpinBox::down-button { width:20px; }
        QFrame#separator { background-color:#27272a; min-height:1px; max-height:1px; border:none; }
        QPushButton#addFeatureBtn {
            background-color:transparent; color:#7c5cff; border:1px solid #7c5cff;
            border-radius:8px; padding:8px 14px; font-size:13px;
        }
        QPushButton#addFeatureBtn:hover { background-color:#7c5cff; color:#ffffff; }
        QPushButton#removeBtn {
            background-color:transparent; color:#ef4444; border:none;
            font-size:16px; font-weight:700; padding:0 6px; min-width:28px;
        }
        QPushButton#removeBtn:hover { color:#ff6b6b; }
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

    auto *title = new QLabel("Додати тариф", card);
    title->setObjectName("dialogTitle");
    form->addWidget(title);

    auto addLabel = [&](const QString &text) {
        auto *l = new QLabel(text, card);
        l->setProperty("role", "fieldLabel");
        form->addWidget(l);
    };

    // Внутрішній ключ
    addLabel("Внутрішній ключ (латиниця, без пробілів)");
    keyEdit = new QLineEdit(card);
    keyEdit->setPlaceholderText("напр. premium або gaming");
    form->addWidget(keyEdit);
    auto *keyHint = new QLabel("Використовується в БД. Не можна змінити після створення.", card);
    keyHint->setObjectName("keyHint");
    form->addWidget(keyHint);

    // Відображувана назва
    addLabel("Відображувана назва");
    displayNameEdit = new QLineEdit(card);
    displayNameEdit->setPlaceholderText("напр. Преміум");
    form->addWidget(displayNameEdit);

    // Ціна
    addLabel("Ціна (грн/год)");
    priceSpin = new QDoubleSpinBox(card);
    priceSpin->setRange(1.0, 10000.0);
    priceSpin->setValue(100.0);
    priceSpin->setDecimals(2);
    priceSpin->setSuffix("  грн/год");
    form->addWidget(priceSpin);

    // Роздільник
    auto *sep = new QFrame(card); sep->setObjectName("separator");
    form->addWidget(sep);

    // Характеристики
    addLabel("Характеристики (по одній на рядок)");

    featuresWidget = new QWidget(card);
    featuresLayout = new QVBoxLayout(featuresWidget);
    featuresLayout->setContentsMargins(0, 0, 0, 0);
    featuresLayout->setSpacing(8);
    form->addWidget(featuresWidget);

    addFeatureBtn = new QPushButton("+ Додати характеристику", card);
    addFeatureBtn->setObjectName("addFeatureBtn");
    addFeatureBtn->setCursor(Qt::PointingHandCursor);
    form->addWidget(addFeatureBtn);
    connect(addFeatureBtn, &QPushButton::clicked, this, [this] { addFeatureRow(); });

    // Додаємо 3 порожніх рядки за замовчуванням
    addFeatureRow();
    addFeatureRow();
    addFeatureRow();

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

void TarifDialog::addFeatureRow(const QString &text)
{
    auto *row = new QWidget(featuresWidget);
    auto *lay = new QHBoxLayout(row);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(8);

    auto *edit = new QLineEdit(row);
    edit->setPlaceholderText("Характеристика...");
    if (!text.isEmpty()) edit->setText(text);
    edit->setStyleSheet(
        "background-color:#18181b; color:#fafafa; border:1px solid #27272a;"
        "border-radius:8px; padding:10px 14px; font-size:14px; min-height:22px;");

    auto *removeBtn = new QPushButton("✕", row);
    removeBtn->setObjectName("removeBtn");
    removeBtn->setCursor(Qt::PointingHandCursor);
    removeBtn->setFixedWidth(32);
    removeBtn->setFixedHeight(42);

    lay->addWidget(edit);
    lay->addWidget(removeBtn);
    featuresLayout->addWidget(row);

    connect(removeBtn, &QPushButton::clicked, this, [this, row] { removeFeatureRow(row); });
    row->show();
}

void TarifDialog::removeFeatureRow(QWidget *row)
{
    if (featuresLayout->count() <= 1) return;  // залишаємо мінімум 1
    featuresLayout->removeWidget(row);
    row->deleteLater();
}

void TarifDialog::setTariff(const TariffInfo &t)
{
    m_editId = t.id;
    setWindowTitle("Редагувати тариф");
    if (auto *title = findChild<QLabel*>("dialogTitle")) title->setText("Редагувати тариф");

    keyEdit->setText(t.name);
    keyEdit->setReadOnly(true);
    keyEdit->setStyleSheet(
        "background-color:#111113; color:#52525b; border:1px solid #1f1f1f;"
        "border-radius:8px; padding:10px 14px; font-size:14px; min-height:22px;");

    displayNameEdit->setText(t.displayName);
    priceSpin->setValue(t.price);

    // Очищаємо і заповнюємо характеристики
    while (featuresLayout->count() > 0) {
        QLayoutItem *item = featuresLayout->takeAt(0);
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
    for (const QString &f : t.features)
        addFeatureRow(f);
    if (t.features.isEmpty())
        addFeatureRow();
}

QString TarifDialog::keyName() const {
    return keyEdit ? keyEdit->text().trimmed().toLower() : "";
}
QString TarifDialog::displayName() const {
    const QString d = displayNameEdit ? displayNameEdit->text().trimmed() : "";
    return d.isEmpty() ? keyName() : d;
}
double TarifDialog::price() const {
    return priceSpin ? priceSpin->value() : 0.0;
}
QStringList TarifDialog::features() const {
    QStringList result;
    for (int i = 0; i < featuresLayout->count(); ++i) {
        QWidget *row = featuresLayout->itemAt(i)->widget();
        if (!row) continue;
        QLineEdit *edit = row->findChild<QLineEdit*>();
        if (edit && !edit->text().trimmed().isEmpty())
            result.append(edit->text().trimmed());
    }
    return result;
}
