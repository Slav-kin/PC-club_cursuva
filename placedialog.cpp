#include "placedialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>

// Відображувані назви тарифів
static QString tariffDisplayName(const QString &name)
{
    if (name == "basic")  return "Базова";
    if (name == "consol") return "Консолі";
    if (name == "pro")    return "Pro";
    if (name == "vip")    return "VIP Зона";
    return name;
}

PlaceDialog::PlaceDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Додати місце");
    setModal(true);
    setMinimumWidth(520);

    setStyleSheet(R"(
        QDialog { background-color: #0a0a0a; }
        QLabel#dialogTitle { color:#ffffff; font-size:22px; font-weight:700; padding-bottom:6px; }
        QLabel[role="fieldLabel"] { color:#ffffff; font-size:13px; font-weight:600; }
        QLabel#configHint { color:#52525b; font-size:12px; font-style:italic; }
        QSpinBox, QComboBox, QLineEdit {
            background-color:#18181b; color:#fafafa; border:1px solid #27272a;
            border-radius:8px; padding:10px 14px; font-size:14px; min-height:22px;
        }
        QSpinBox:focus, QComboBox:focus, QLineEdit:focus { border:1px solid #7c5cff; }
        QSpinBox::up-button, QSpinBox::down-button { width:20px; }
        QComboBox::drop-down { border:none; width:28px; }
        QComboBox::down-arrow {
            image:none; width:0px; height:0px;
            border-left:5px solid transparent; border-right:5px solid transparent;
            border-top:6px solid #a1a1aa; margin-right:12px;
        }
        QComboBox QAbstractItemView {
            background-color:#18181b; color:#fafafa; border:1px solid #27272a;
            selection-background-color:#7c5cff; outline:0;
        }
        QFrame#separator { background-color:#27272a; min-height:1px; max-height:1px; }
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

    auto *title = new QLabel("Додати місце", card);
    title->setObjectName("dialogTitle");
    form->addWidget(title);

    auto addLabel = [&](const QString &text) {
        auto *l = new QLabel(text, card);
        l->setProperty("role", "fieldLabel");
        form->addWidget(l);
    };

    // --- Номер місця ---
    addLabel("Номер місця");
    numberSpin = new QSpinBox(card);
    numberSpin->setRange(1, 999);
    numberSpin->setValue(1);
    form->addWidget(numberSpin);

    // --- Тариф ---
    addLabel("Тариф");
    tariffCombo = new QComboBox(card);
    const auto tariffs = DatabaseManager::instance().fetchPlacesForCombo();
    // fetchPlacesForCombo дає місця, не тарифи — беремо тарифи з fetchPlacesFullInfo або окремо
    // Використовуємо прямий запит через fetchPlacesFullInfo щоб не дублювати метод
    // Але простіше — зробимо список вручну з БД через існуючий метод
    {
        QSqlQuery tq;
        tq.exec("SELECT tariff_id, tariff_name, tariff_price FROM tariffs ORDER BY tariff_id");
        while (tq.next()) {
            const int    tid   = tq.value(0).toInt();
            const QString name = tq.value(1).toString();
            const double price = tq.value(2).toDouble();
            tariffCombo->addItem(
                QString("%1 — %2 ₴/год").arg(tariffDisplayName(name)).arg(QString::number(price, 'f', 0)),
                tid
            );
            tariffCombo->setItemData(tariffCombo->count()-1, name, Qt::UserRole+1);
        }
    }
    form->addWidget(tariffCombo);

    // --- Статус ---
    addLabel("Статус");
    statusCombo = new QComboBox(card);
    statusCombo->addItem("Активне",       "active");
    statusCombo->addItem("Неактивне",     "inactive");
    statusCombo->addItem("Заброньоване",  "booked");
    form->addWidget(statusCombo);

    // --- Роздільник ---
    auto *sep = new QFrame(card); sep->setObjectName("separator");
    form->addWidget(sep);

    // --- Конфігурація заліза ---
    configHintLbl = new QLabel("Конфігурація нижче спільна для всіх місць цього тарифу.\n"
                                "Зміна вплине на всі місця з тим самим тарифом.", card);
    configHintLbl->setObjectName("configHint");
    configHintLbl->setWordWrap(true);
    form->addWidget(configHintLbl);

    addLabel("CPU");
    cpuEdit = new QLineEdit(card);
    cpuEdit->setPlaceholderText("напр. Intel i7-12700K");
    form->addWidget(cpuEdit);

    addLabel("GPU");
    gpuEdit = new QLineEdit(card);
    gpuEdit->setPlaceholderText("напр. RTX 4070");
    form->addWidget(gpuEdit);

    addLabel("RAM");
    ramEdit = new QLineEdit(card);
    ramEdit->setPlaceholderText("напр. 16GB");
    form->addWidget(ramEdit);

    addLabel("Storage");
    storageEdit = new QLineEdit(card);
    storageEdit->setPlaceholderText("напр. 1TB NVMe");
    form->addWidget(storageEdit);

    // --- Кнопки ---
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
    connect(tariffCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PlaceDialog::onTariffChanged);

    // Завантажити конфіг першого тарифу
    onTariffChanged(0);
}

void PlaceDialog::onTariffChanged(int /*index*/)
{
    if (!tariffCombo || tariffCombo->currentIndex() < 0) return;
    const int tariffId = tariffCombo->currentData().toInt();

    // Завантажуємо поточний конфіг цього тарифу
    QSqlQuery q;
    q.prepare("SELECT tariff_configuration FROM tariffs WHERE tariff_id=?");
    q.addBindValue(tariffId);
    if (!q.exec() || !q.next()) return;

    const QString cfg = q.value(0).toString();
    if (cfg.isEmpty()) {
        cpuEdit->clear(); gpuEdit->clear();
        ramEdit->clear(); storageEdit->clear();
        return;
    }

    const QStringList parts = cfg.split('|');
    cpuEdit    ->setText(parts.size() > 0 ? parts[0].trimmed() : "");
    gpuEdit    ->setText(parts.size() > 1 ? parts[1].trimmed() : "");
    ramEdit    ->setText(parts.size() > 2 ? parts[2].trimmed() : "");
    storageEdit->setText(parts.size() > 3 ? parts[3].trimmed() : "");
}

void PlaceDialog::setPlace(const PlaceFullInfo &p)
{
    m_editPlaceId = p.placeId;
    setWindowTitle("Редагувати місце");
    if (auto *t = findChild<QLabel*>("dialogTitle")) t->setText("Редагувати місце");

    numberSpin->setValue(p.placeNumber);

    // Вибрати тариф
    for (int i = 0; i < tariffCombo->count(); ++i) {
        if (tariffCombo->itemData(i).toInt() == p.tariffId) {
            tariffCombo->setCurrentIndex(i);
            break;
        }
    }

    // Статус
    const int si = statusCombo->findData(p.placeStatus);
    statusCombo->setCurrentIndex(si < 0 ? 0 : si);

    // Конфіг (вже підставиться через onTariffChanged, але перезаписуємо точними даними місця)
    cpuEdit    ->setText(p.cpu);
    gpuEdit    ->setText(p.gpu);
    ramEdit    ->setText(p.ram);
    storageEdit->setText(p.storage);
}

int     PlaceDialog::placeNumber() const { return numberSpin  ? numberSpin->value() : 0; }
int     PlaceDialog::tariffId()    const { return tariffCombo ? tariffCombo->currentData().toInt() : 0; }
QString PlaceDialog::placeStatus() const { return statusCombo ? statusCombo->currentData().toString() : "active"; }
QString PlaceDialog::cpu()         const { return cpuEdit     ? cpuEdit->text().trimmed() : ""; }
QString PlaceDialog::gpu()         const { return gpuEdit     ? gpuEdit->text().trimmed() : ""; }
QString PlaceDialog::ram()         const { return ramEdit     ? ramEdit->text().trimmed() : ""; }
QString PlaceDialog::storage()     const { return storageEdit ? storageEdit->text().trimmed() : ""; }
