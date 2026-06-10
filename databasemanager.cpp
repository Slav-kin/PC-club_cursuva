#include "databasemanager.h"
#include <QDebug>
#include <QSqlError>
#include <QVariant>
#include <QDateTime>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

bool DatabaseManager::initDatabase() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("pcclub.db");
    if (!db.open()) { qDebug() << "Помилка відкриття БД!"; return false; }
    QSqlQuery query;
    query.exec(R"(CREATE TABLE IF NOT EXISTS tariffs (
        tariff_id   INTEGER PRIMARY KEY AUTOINCREMENT,
        tariff_name TEXT NOT NULL,
        tariff_display_name TEXT,
        tariff_price REAL NOT NULL,
        tariff_configuration TEXT))");

    // Міграція: якщо таблиця стара (немає tariff_display_name) — додаємо колонку
    query.exec("ALTER TABLE tariffs ADD COLUMN tariff_display_name TEXT");
    // Помилка "duplicate column" — це нормально, ігноруємо
    query.exec(R"(CREATE TABLE IF NOT EXISTS clients (
        client_id  INTEGER PRIMARY KEY AUTOINCREMENT,
        first_name TEXT, last_name TEXT,
        nickname TEXT UNIQUE, email TEXT UNIQUE, phone TEXT UNIQUE,
        balance REAL DEFAULT 0.00,
        status TEXT CHECK(status IN ('active','inactive')) DEFAULT 'active'))");
    query.exec(R"(CREATE TABLE IF NOT EXISTS places (
        place_id     INTEGER PRIMARY KEY AUTOINCREMENT,
        place_number INTEGER UNIQUE NOT NULL,
        status       TEXT CHECK(status IN ('active','inactive','booked')) DEFAULT 'active',
        tariff_id    INTEGER NOT NULL,
        FOREIGN KEY (tariff_id) REFERENCES tariffs(tariff_id) ON DELETE RESTRICT))");
    query.exec(R"(CREATE TABLE IF NOT EXISTS bookings (
        book_id INTEGER PRIMARY KEY AUTOINCREMENT,
        client_id INTEGER NOT NULL, place_id INTEGER NOT NULL,
        book_time TEXT NOT NULL, book_length_minutes INTEGER NOT NULL,
        status TEXT CHECK(status IN ('active','cancel','completed','client_did_not_come')) DEFAULT 'active',
        created_at TEXT DEFAULT (datetime('now')),
        FOREIGN KEY (client_id) REFERENCES clients(client_id) ON DELETE CASCADE,
        FOREIGN KEY (place_id)  REFERENCES places(place_id) ON DELETE CASCADE))");
    query.exec(R"(CREATE TABLE IF NOT EXISTS sessions (
        session_id INTEGER PRIMARY KEY AUTOINCREMENT,
        client_id INTEGER NOT NULL, place_id INTEGER NOT NULL, tariff_id INTEGER NOT NULL,
        start_session TEXT DEFAULT (datetime('now','localtime')),
        expected_end_time TEXT, end_session TEXT,
        status TEXT CHECK(status IN ('active','inactive','completed')) DEFAULT 'active',
        game_account TEXT CHECK(game_account IN ('own','club')) DEFAULT 'club',
        total_price REAL DEFAULT 0.00,
        FOREIGN KEY (client_id) REFERENCES clients(client_id) ON DELETE CASCADE,
        FOREIGN KEY (place_id)  REFERENCES places(place_id) ON DELETE CASCADE,
        FOREIGN KEY (tariff_id) REFERENCES tariffs(tariff_id) ON DELETE RESTRICT))");
    query.exec(R"(CREATE TABLE IF NOT EXISTS payments (
        payment_id INTEGER PRIMARY KEY AUTOINCREMENT,
        client_id INTEGER NOT NULL, amount REAL NOT NULL,
        type TEXT CHECK(type IN ('deposit','session','booking')),
        created_at TEXT DEFAULT (datetime('now','localtime')),
        FOREIGN KEY (client_id) REFERENCES clients(client_id)))");
    qDebug() << "БД успішно ініціалізована!";
    return true;
}

bool DatabaseManager::isOpen() const { return db.isOpen(); }

void DatabaseManager::seedIfEmpty() {
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM tariffs");
    if (q.next() && q.value(0).toInt() == 0) {
        q.exec("INSERT INTO tariffs (tariff_name, tariff_display_name, tariff_price, tariff_configuration) "
               "VALUES ('basic', 'Basic', 80.0, 'RTX 3070 / i5|144Hz fullHD монітори|Сучасна периферія|Швидкий інтернет|Комфортне ігрове крісло')");
        q.exec("INSERT INTO tariffs (tariff_name, tariff_display_name, tariff_price, tariff_configuration) "
               "VALUES ('consol', 'Console', 100.0, 'PS5 / Xbox Series X|4K HDR телевізор|Ексклюзивні ігри|До 4 гравців|М''які дивани')");
        q.exec("INSERT INTO tariffs (tariff_name, tariff_display_name, tariff_price, tariff_configuration) "
               "VALUES ('pro', 'Pro', 120.0, 'RTX 4070 / i5|165Hz 2K монітор|Покращена периферія|Комфортне місце|Швидкий інтернет')");
        q.exec("INSERT INTO tariffs (tariff_name, tariff_display_name, tariff_price, tariff_configuration) "
               "VALUES ('vip', 'VIP', 150.0, 'RTX 4090 / i7|240Hz 4K монітор|Преміум периферія|Приватне місце|Безкоштовні снеки')");
        // Якщо тарифи вже є але конфіги порожні — заповнити
        q.exec("UPDATE tariffs SET tariff_configuration='RTX 3070 / i5|144Hz fullHD монітори|Сучасна периферія|Швидкий інтернет|Комфортне ігрове крісло' "
               "WHERE tariff_name='basic' AND (tariff_configuration IS NULL OR tariff_configuration='')");
        // Заповнити display_name якщо порожній
        q.exec("UPDATE tariffs SET tariff_display_name='Basic'   WHERE tariff_name='basic'  AND (tariff_display_name IS NULL OR tariff_display_name='')");
        q.exec("UPDATE tariffs SET tariff_display_name='Console' WHERE tariff_name='consol' AND (tariff_display_name IS NULL OR tariff_display_name='')");
        q.exec("UPDATE tariffs SET tariff_display_name='Pro'     WHERE tariff_name='pro'    AND (tariff_display_name IS NULL OR tariff_display_name='')");
        q.exec("UPDATE tariffs SET tariff_display_name='VIP'     WHERE tariff_name='vip'    AND (tariff_display_name IS NULL OR tariff_display_name='')");
        q.exec("UPDATE tariffs SET tariff_configuration='PS5 / Xbox Series X|4K HDR телевізор|Ексклюзивні ігри|До 4 гравців|М''які дивани' "
               "WHERE tariff_name='consol' AND (tariff_configuration IS NULL OR tariff_configuration='')");
        q.exec("UPDATE tariffs SET tariff_configuration='RTX 4070 / i5|165Hz 2K монітор|Покращена периферія|Комфортне місце|Швидкий інтернет' "
               "WHERE tariff_name='pro' AND (tariff_configuration IS NULL OR tariff_configuration='')");
        q.exec("UPDATE tariffs SET tariff_configuration='RTX 4090 / i7|240Hz 4K монітор|Преміум периферія|Приватне місце|Безкоштовні снеки' "
               "WHERE tariff_name='vip' AND (tariff_configuration IS NULL OR tariff_configuration='')");
    }

    q.exec("SELECT COUNT(*) FROM places");
    if (q.next() && q.value(0).toInt() == 0) {
        auto tariffIdByName = [&](const QString &name) {
            QSqlQuery t; t.prepare("SELECT tariff_id FROM tariffs WHERE tariff_name = ?");
            t.addBindValue(name); t.exec();
            return t.next() ? t.value(0).toInt() : 0;
        };
        const int basic=tariffIdByName("basic"), consol=tariffIdByName("consol"),
                  pro=tariffIdByName("pro"),     vip=tariffIdByName("vip");
        auto addPlace = [&](int n, int tid) {
            QSqlQuery ins; ins.prepare("INSERT INTO places (place_number, tariff_id) VALUES (?, ?)");
            ins.addBindValue(n); ins.addBindValue(tid); ins.exec();
        };
        for (int i = 1;  i <= 5;  ++i) addPlace(i, basic);
        for (int i = 6;  i <= 10; ++i) addPlace(i, consol);
        for (int i = 11; i <= 15; ++i) addPlace(i, pro);
        for (int i = 16; i <= 20; ++i) addPlace(i, vip);
    }
}

void DatabaseManager::debugDump() {
    QSqlQuery q;
    qDebug() << "==================== DB DUMP ====================";
    qDebug() << "--- TARIFFS ---";
    if (!q.exec("SELECT tariff_id, tariff_name, tariff_price FROM tariffs")) qDebug() << "  ERROR:" << q.lastError().text();
    while (q.next()) qDebug() << q.value(0).toInt() << q.value(1).toString() << q.value(2).toDouble();
    qDebug() << "--- CLIENTS ---";
    if (!q.exec("SELECT client_id, nickname, status FROM clients")) qDebug() << "  ERROR:" << q.lastError().text();
    while (q.next()) qDebug() << q.value(0).toInt() << q.value(1).toString() << q.value(2).toString();
    qDebug() << "--- ACTIVE SESSIONS ---";
    if (!q.exec("SELECT session_id, client_id, place_id FROM sessions WHERE status='active'")) qDebug() << "  ERROR:" << q.lastError().text();
    while (q.next()) qDebug() << "session" << q.value(0).toInt() << "client" << q.value(1).toInt() << "place" << q.value(2).toInt();
    qDebug() << "==================================================";
}

// ============== Dashboard ==============
QList<PlaceInfo> DatabaseManager::fetchPlaces() {
    QList<PlaceInfo> list;
    QSqlQuery q;
    const bool ok = q.exec(R"(
        SELECT p.place_id, p.place_number, p.status, t.tariff_name, c.nickname, b.book_id
        FROM places p
        LEFT JOIN tariffs  t ON t.tariff_id = p.tariff_id
        LEFT JOIN sessions s ON s.place_id  = p.place_id AND s.status = 'active'
        LEFT JOIN clients  c ON c.client_id = s.client_id
        LEFT JOIN bookings b ON b.place_id  = p.place_id AND b.status = 'active'
        ORDER BY p.place_number
    )");
    if (!ok) { qDebug() << "fetchPlaces:" << q.lastError().text(); return list; }
    while (q.next()) {
        PlaceInfo p;
        p.placeId        = q.value(0).toInt();
        p.placeNumber    = q.value(1).toInt();
        const QString ps = q.value(2).toString();
        p.tariffName     = q.value(3).toString();
        p.clientNickname = q.value(4).toString();
        const bool booked = !q.value(5).isNull();
        if (ps == "inactive")                 p.displayStatus = "inactive";
        else if (!p.clientNickname.isEmpty()) p.displayStatus = "busy";
        else if (ps == "booked" || booked)    p.displayStatus = "booked";
        else                                  p.displayStatus = "free";
        list.append(p);
    }
    return list;
}
int DatabaseManager::countOccupiedPlaces() {
    QSqlQuery q; q.exec("SELECT COUNT(*) FROM sessions WHERE status='active'");
    return q.next() ? q.value(0).toInt() : 0;
}
int DatabaseManager::countActiveClients() {
    QSqlQuery q; q.exec("SELECT COUNT(*) FROM clients WHERE status='active'");
    return q.next() ? q.value(0).toInt() : 0;
}
int DatabaseManager::countSessionsToday() {
    QSqlQuery q; q.exec("SELECT COUNT(*) FROM sessions WHERE date(start_session)=date('now','localtime')");
    return q.next() ? q.value(0).toInt() : 0;
}
double DatabaseManager::revenueToday() {
    QSqlQuery q; q.exec("SELECT IFNULL(SUM(amount),0) FROM payments WHERE date(created_at)=date('now','localtime')");
    return q.next() ? q.value(0).toDouble() : 0.0;
}

// ============== Clients ==============
static QVariant nullIfEmpty(const QString &s) {
    return s.trimmed().isEmpty() ? QVariant(QMetaType(QMetaType::QString)) : QVariant(s.trimmed());
}
QList<ClientInfo> DatabaseManager::fetchClients(const QString &search) {
    QList<ClientInfo> list; QSqlQuery q;
    if (search.trimmed().isEmpty()) {
        q.prepare("SELECT client_id, first_name, last_name, nickname, email, phone, balance, status "
                  "FROM clients ORDER BY client_id DESC");
    } else {
        q.prepare("SELECT client_id, first_name, last_name, nickname, email, phone, balance, status "
                  "FROM clients WHERE IFNULL(first_name,'') LIKE :s OR IFNULL(last_name,'') LIKE :s "
                  "OR IFNULL(nickname,'') LIKE :s OR IFNULL(email,'') LIKE :s OR IFNULL(phone,'') LIKE :s "
                  "ORDER BY client_id DESC");
        q.bindValue(":s", "%" + search.trimmed() + "%");
    }
    if (!q.exec()) { qDebug() << "fetchClients:" << q.lastError().text(); return list; }
    while (q.next()) {
        ClientInfo c;
        c.id=q.value(0).toInt(); c.firstName=q.value(1).toString(); c.lastName=q.value(2).toString();
        c.nickname=q.value(3).toString(); c.email=q.value(4).toString(); c.phone=q.value(5).toString();
        c.balance=q.value(6).toDouble(); c.status=q.value(7).toString();
        list.append(c);
    }
    return list;
}
bool DatabaseManager::insertClient(const ClientInfo &c, QString *errorOut) {
    QSqlQuery q;
    q.prepare("INSERT INTO clients (first_name, last_name, nickname, email, phone, balance, status) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(nullIfEmpty(c.firstName)); q.addBindValue(nullIfEmpty(c.lastName));
    q.addBindValue(nullIfEmpty(c.nickname));  q.addBindValue(nullIfEmpty(c.email));
    q.addBindValue(nullIfEmpty(c.phone));     q.addBindValue(c.balance);
    q.addBindValue(c.status.isEmpty() ? "active" : c.status);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}
bool DatabaseManager::updateClient(const ClientInfo &c, QString *errorOut) {
    QSqlQuery q;
    q.prepare("UPDATE clients SET first_name=?, last_name=?, nickname=?, email=?, phone=?, "
              "balance=?, status=? WHERE client_id=?");
    q.addBindValue(nullIfEmpty(c.firstName)); q.addBindValue(nullIfEmpty(c.lastName));
    q.addBindValue(nullIfEmpty(c.nickname));  q.addBindValue(nullIfEmpty(c.email));
    q.addBindValue(nullIfEmpty(c.phone));     q.addBindValue(c.balance);
    q.addBindValue(c.status.isEmpty() ? "active" : c.status); q.addBindValue(c.id);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

// ============== Sessions ==============
QList<SessionInfo> DatabaseManager::fetchSessions() {
    QList<SessionInfo> list; QSqlQuery q;
    const bool ok = q.exec(R"(
        SELECT
            s.session_id,
            s.client_id,
            COALESCE(NULLIF(TRIM(IFNULL(c.first_name,'') || ' ' || IFNULL(c.last_name,'')), ''),
                     IFNULL(c.nickname, '—')) AS client_name,
            p.place_number,
            s.start_session,
            IFNULL(s.end_session, '') AS end_session,
            s.status,
            s.game_account,
            s.total_price,
            t.tariff_price
        FROM sessions s
        LEFT JOIN clients c ON c.client_id = s.client_id
        LEFT JOIN places  p ON p.place_id  = s.place_id
        LEFT JOIN tariffs t ON t.tariff_id = s.tariff_id
        ORDER BY s.session_id DESC
    )");
    if (!ok) { qDebug() << "fetchSessions:" << q.lastError().text(); return list; }
    while (q.next()) {
        SessionInfo s;
        s.id              = q.value(0).toInt();
        s.clientId        = q.value(1).toInt();
        s.clientFullName  = q.value(2).toString();
        s.placeNumber     = q.value(3).toInt();
        s.startSessionRaw = q.value(4).toString();
        s.endSessionRaw   = q.value(5).toString();
        s.status          = q.value(6).toString();
        s.gameAccount     = q.value(7).toString();
        s.totalPrice      = q.value(8).toDouble();
        s.tariffPrice     = q.value(9).toDouble();
        list.append(s);
    }
    return list;
}

int DatabaseManager::countActiveSessions() {
    QSqlQuery q; q.exec("SELECT COUNT(*) FROM sessions WHERE status='active'");
    return q.next() ? q.value(0).toInt() : 0;
}
int DatabaseManager::countTotalSessionsToday() {
    QSqlQuery q; q.exec("SELECT COUNT(*) FROM sessions WHERE date(start_session)=date('now','localtime')");
    return q.next() ? q.value(0).toInt() : 0;
}
double DatabaseManager::earnedToday() {
    // Сума total_price завершених сесій, що закінчилися сьогодні
    QSqlQuery q; q.exec(
        "SELECT IFNULL(SUM(total_price),0) FROM sessions "
        "WHERE status='completed' AND date(end_session)=date('now','localtime')"
    );
    return q.next() ? q.value(0).toDouble() : 0.0;
}

bool DatabaseManager::createSession(int clientId, int placeId, int tariffId,
                                    const QString &gameAccount, QString *errorOut)
{
    // Перевірка: чи на цьому місці немає вже активної сесії
    QSqlQuery check;
    check.prepare("SELECT COUNT(*) FROM sessions WHERE place_id=? AND status='active'");
    check.addBindValue(placeId);
    if (!check.exec() || !check.next()) {
        if (errorOut) *errorOut = check.lastError().text();
        return false;
    }
    if (check.value(0).toInt() > 0) {
        if (errorOut) *errorOut = "На цьому місці вже є активна сесія.";
        return false;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO sessions (client_id, place_id, tariff_id, game_account, status) "
              "VALUES (?, ?, ?, ?, 'active')");
    q.addBindValue(clientId);
    q.addBindValue(placeId);
    q.addBindValue(tariffId);
    q.addBindValue(gameAccount.isEmpty() ? "club" : gameAccount);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

bool DatabaseManager::endSession(int sessionId, QString *errorOut)
{
    // Дізнаємось деталі для розрахунку ціни
    QSqlQuery q;
    q.prepare(R"(
        SELECT s.client_id, s.start_session, t.tariff_price
        FROM sessions s
        LEFT JOIN tariffs t ON t.tariff_id = s.tariff_id
        WHERE s.session_id = ? AND s.status = 'active'
    )");
    q.addBindValue(sessionId);
    if (!q.exec() || !q.next()) {
        if (errorOut) *errorOut = "Сесію не знайдено або вона вже завершена.";
        return false;
    }
    const int clientId        = q.value(0).toInt();
    const QString startStr    = q.value(1).toString();
    const double pricePerHour = q.value(2).toDouble();

    // Розрахунок тривалості в годинах
    const QDateTime startDt = QDateTime::fromString(startStr, "yyyy-MM-dd HH:mm:ss");
    const QDateTime nowDt   = QDateTime::currentDateTime();
    qint64 secs = startDt.isValid() ? startDt.secsTo(nowDt) : 0;
    if (secs < 0) secs = 0;
    const double hours = secs / 3600.0;
    const double total = hours * pricePerHour;

    // Оновити сесію
    QSqlQuery upd;
    upd.prepare("UPDATE sessions SET status='completed', "
                "end_session=datetime('now','localtime'), total_price=? "
                "WHERE session_id=?");
    upd.addBindValue(total);
    upd.addBindValue(sessionId);
    if (!upd.exec()) { if (errorOut) *errorOut = upd.lastError().text(); return false; }

    // Додати платіж (для статистики "Дохід сьогодні")
    QSqlQuery pay;
    pay.prepare("INSERT INTO payments (client_id, amount, type) VALUES (?, ?, 'session')");
    pay.addBindValue(clientId);
    pay.addBindValue(total);
    pay.exec();

    return true;
}

QList<PlaceForCombo> DatabaseManager::fetchPlacesForCombo() {
    QList<PlaceForCombo> list;
    QSqlQuery q;
    const bool ok = q.exec(R"(
        SELECT
            p.place_id, p.place_number, p.tariff_id, t.tariff_name, t.tariff_price,
            (SELECT COUNT(*) FROM sessions s WHERE s.place_id = p.place_id AND s.status='active') AS active_cnt
        FROM places p
        LEFT JOIN tariffs t ON t.tariff_id = p.tariff_id
        WHERE p.status = 'active'
        ORDER BY p.place_number
    )");
    if (!ok) { qDebug() << "fetchPlacesForCombo:" << q.lastError().text(); return list; }
    while (q.next()) {
        PlaceForCombo p;
        p.placeId     = q.value(0).toInt();
        p.placeNumber = q.value(1).toInt();
        p.tariffId    = q.value(2).toInt();
        p.tariffName  = q.value(3).toString();
        p.tariffPrice = q.value(4).toDouble();
        p.isFree      = q.value(5).toInt() == 0;
        list.append(p);
    }
    return list;
}

// ============== Bookings ==============
QList<BookingInfo> DatabaseManager::fetchBookings() {
    QList<BookingInfo> list;
    QSqlQuery q;
    const bool ok = q.exec(R"(
        SELECT
            b.book_id,
            b.client_id,
            COALESCE(NULLIF(TRIM(IFNULL(c.first_name,'') || ' ' || IFNULL(c.last_name,'')), ''),
                     IFNULL(c.nickname, '—')) AS client_name,
            p.place_number,
            b.book_time,
            b.book_length_minutes,
            b.status
        FROM bookings b
        LEFT JOIN clients c ON c.client_id = b.client_id
        LEFT JOIN places  p ON p.place_id  = b.place_id
        ORDER BY b.book_id DESC
    )");
    if (!ok) { qDebug() << "fetchBookings:" << q.lastError().text(); return list; }
    while (q.next()) {
        BookingInfo b;
        b.id               = q.value(0).toInt();
        b.clientId         = q.value(1).toInt();
        b.clientFullName   = q.value(2).toString();
        b.placeNumber      = q.value(3).toInt();
        b.bookTimeRaw      = q.value(4).toString();
        b.bookLengthMinutes= q.value(5).toInt();
        b.status           = q.value(6).toString();
        list.append(b);
    }
    return list;
}

int DatabaseManager::countActiveBookings() {
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM bookings WHERE status='active'");
    return q.next() ? q.value(0).toInt() : 0;
}

int DatabaseManager::countSoonBookings() {
    // Активні бронювання, що розпочнуться в наступні 30 хвилин
    QSqlQuery q;
    q.exec(R"(
        SELECT COUNT(*) FROM bookings
        WHERE status = 'active'
          AND book_time BETWEEN datetime('now','localtime')
                            AND datetime('now','localtime','+30 minutes')
    )");
    return q.next() ? q.value(0).toInt() : 0;
}

int DatabaseManager::countTotalBookings() {
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM bookings");
    return q.next() ? q.value(0).toInt() : 0;
}

bool DatabaseManager::createBooking(int clientId, int placeId,
                                    const QString &bookTime, int lengthMinutes,
                                    QString *errorOut)
{
    QSqlQuery q;
    q.prepare("INSERT INTO bookings (client_id, place_id, book_time, book_length_minutes, status) "
              "VALUES (?, ?, ?, ?, 'active')");
    q.addBindValue(clientId);
    q.addBindValue(placeId);
    q.addBindValue(bookTime);
    q.addBindValue(lengthMinutes);
    if (!q.exec()) {
        if (errorOut) *errorOut = q.lastError().text();
        qDebug() << "createBooking:" << q.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::cancelBooking(int bookingId, QString *errorOut)
{
    QSqlQuery q;
    q.prepare("UPDATE bookings SET status='cancel' WHERE book_id=?");
    q.addBindValue(bookingId);
    if (!q.exec()) {
        if (errorOut) *errorOut = q.lastError().text();
        qDebug() << "cancelBooking:" << q.lastError().text();
        return false;
    }
    return true;
}

// ============== Places full info ==============

// Допоміжна: розбиває "A|B|C|D|E" на поля PlaceFullInfo
static void parseConfig(const QString &cfg, PlaceFullInfo &p)
{
    const QStringList parts = cfg.split('|');
    // Формат: рядки 0..N — характеристики у вільному порядку
    // Ми шукаємо за ключовими словами щоб не залежати від порядку
    for (const QString &part : parts) {
        const QString t = part.trimmed();
        if (t.contains("CPU", Qt::CaseInsensitive) || t.contains("i5") || t.contains("i7") ||
            t.contains("i9") || t.contains("Ryzen") || t.contains("PS5") || t.contains("Xbox")) {
            if (p.cpu.isEmpty()) { p.cpu = t; continue; }
        }
        if (t.contains("GPU", Qt::CaseInsensitive) || t.contains("RTX") || t.contains("GTX") ||
            t.contains("RX ") || t.contains("Arc")) {
            if (p.gpu.isEmpty()) { p.gpu = t; continue; }
        }
        if (t.contains("RAM", Qt::CaseInsensitive) || t.contains("GB") || t.contains("GB ")) {
            if (p.ram.isEmpty()) { p.ram = t; continue; }
        }
        if (t.contains("TB") || t.contains("SSD") || t.contains("NVMe") ||
            t.contains("Storage", Qt::CaseInsensitive) || t.contains("HDD")) {
            if (p.storage.isEmpty()) { p.storage = t; continue; }
        }
    }
    // Якщо конфіг у форматі "значення|значення|значення|значення" (позиційний)
    // і ключові слова не спрацювали — беремо позиційно
    if (p.cpu.isEmpty() && parts.size() >= 1) p.cpu     = parts[0].trimmed();
    if (p.gpu.isEmpty() && parts.size() >= 2) p.gpu     = parts[1].trimmed();
    if (p.ram.isEmpty() && parts.size() >= 3) p.ram     = parts[2].trimmed();
    if (p.storage.isEmpty() && parts.size() >= 4) p.storage = parts[3].trimmed();
}

QList<PlaceFullInfo> DatabaseManager::fetchPlacesFullInfo()
{
    QList<PlaceFullInfo> list;
    QSqlQuery q;
    const bool ok = q.exec(R"(
        SELECT
            p.place_id,
            p.place_number,
            p.status,
            t.tariff_id,
            t.tariff_name,
            t.tariff_price,
            IFNULL(t.tariff_configuration, '') AS config,
            (SELECT COUNT(*) FROM sessions s
             WHERE s.place_id = p.place_id AND s.status = 'active') AS active_sess
        FROM places p
        LEFT JOIN tariffs t ON t.tariff_id = p.tariff_id
        ORDER BY p.place_number
    )");
    if (!ok) { qDebug() << "fetchPlacesFullInfo:" << q.lastError().text(); return list; }
    while (q.next()) {
        PlaceFullInfo p;
        p.placeId       = q.value(0).toInt();
        p.placeNumber   = q.value(1).toInt();
        p.placeStatus   = q.value(2).toString();
        p.tariffId      = q.value(3).toInt();
        p.tariffName    = q.value(4).toString();
        p.tariffPrice   = q.value(5).toDouble();
        p.hasActiveSess = q.value(7).toInt() > 0;
        parseConfig(q.value(6).toString(), p);
        list.append(p);
    }
    return list;
}

bool DatabaseManager::insertPlace(int placeNumber, int tariffId, QString *errorOut)
{
    // Перевірка: чи номер вже зайнятий
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM places WHERE place_number = ?");
    chk.addBindValue(placeNumber);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        if (errorOut) *errorOut = QString("Місце #%1 вже існує.").arg(placeNumber);
        return false;
    }
    QSqlQuery q;
    q.prepare("INSERT INTO places (place_number, tariff_id, status) VALUES (?, ?, 'active')");
    q.addBindValue(placeNumber);
    q.addBindValue(tariffId);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

bool DatabaseManager::updatePlace(int placeId, int placeNumber, int tariffId,
                                  const QString &status, QString *errorOut)
{
    // Перевірка: чи номер вже зайнятий іншим місцем
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM places WHERE place_number = ? AND place_id != ?");
    chk.addBindValue(placeNumber);
    chk.addBindValue(placeId);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        if (errorOut) *errorOut = QString("Місце #%1 вже існує.").arg(placeNumber);
        return false;
    }
    QSqlQuery q;
    q.prepare("UPDATE places SET place_number=?, tariff_id=?, status=? WHERE place_id=?");
    q.addBindValue(placeNumber);
    q.addBindValue(tariffId);
    q.addBindValue(status);
    q.addBindValue(placeId);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

bool DatabaseManager::updateTariffConfig(int tariffId,
                                         const QString &cpu, const QString &gpu,
                                         const QString &ram, const QString &storage,
                                         QString *errorOut)
{
    const QString cfg = QString("%1|%2|%3|%4").arg(cpu.trimmed(), gpu.trimmed(),
                                                    ram.trimmed(), storage.trimmed());
    QSqlQuery q;
    q.prepare("UPDATE tariffs SET tariff_configuration=? WHERE tariff_id=?");
    q.addBindValue(cfg);
    q.addBindValue(tariffId);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

// ============== Tariffs CRUD ==============

QList<TariffInfo> DatabaseManager::fetchTariffs()
{
    QList<TariffInfo> list;
    QSqlQuery q;
    const bool ok = q.exec(R"(
        SELECT
            t.tariff_id,
            t.tariff_name,
            IFNULL(t.tariff_display_name, t.tariff_name) AS display_name,
            t.tariff_price,
            IFNULL(t.tariff_configuration, '') AS config,
            (SELECT COUNT(*) FROM places p WHERE p.tariff_id = t.tariff_id) AS places_cnt
        FROM tariffs t
        ORDER BY t.tariff_id
    )");
    if (!ok) { qDebug() << "fetchTariffs:" << q.lastError().text(); return list; }
    while (q.next()) {
        TariffInfo t;
        t.id          = q.value(0).toInt();
        t.name        = q.value(1).toString();
        t.displayName = q.value(2).toString();
        t.price       = q.value(3).toDouble();
        t.placesCount = q.value(5).toInt();
        // Розбиваємо конфіг на список характеристик
        const QString cfg = q.value(4).toString();
        if (!cfg.isEmpty()) {
            for (const QString &f : cfg.split('|'))
                if (!f.trimmed().isEmpty()) t.features.append(f.trimmed());
        }
        list.append(t);
    }
    return list;
}

bool DatabaseManager::insertTariff(const QString &name, const QString &displayName,
                                   double price, const QStringList &features,
                                   QString *errorOut)
{
    // Перевірка унікальності ключа
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM tariffs WHERE tariff_name = ?");
    chk.addBindValue(name.trimmed().toLower());
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        if (errorOut) *errorOut = QString("Тариф з ключем '%1' вже існує.").arg(name);
        return false;
    }
    const QString cfg = features.join('|');
    QSqlQuery q;
    q.prepare("INSERT INTO tariffs (tariff_name, tariff_display_name, tariff_price, tariff_configuration) "
              "VALUES (?, ?, ?, ?)");
    q.addBindValue(name.trimmed().toLower());
    q.addBindValue(displayName.trimmed().isEmpty() ? name.trimmed() : displayName.trimmed());
    q.addBindValue(price);
    q.addBindValue(cfg);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

bool DatabaseManager::updateTariff(int tariffId, const QString &displayName,
                                   double price, const QStringList &features,
                                   QString *errorOut)
{
    const QString cfg = features.join('|');
    QSqlQuery q;
    q.prepare("UPDATE tariffs SET tariff_display_name=?, tariff_price=?, tariff_configuration=? "
              "WHERE tariff_id=?");
    q.addBindValue(displayName.trimmed());
    q.addBindValue(price);
    q.addBindValue(cfg);
    q.addBindValue(tariffId);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

bool DatabaseManager::deleteTariff(int tariffId, QString *errorOut)
{
    // Перевірка: чи є місця з цим тарифом
    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM places WHERE tariff_id = ?");
    chk.addBindValue(tariffId);
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        if (errorOut) *errorOut = "Неможливо видалити тариф: є місця що його використовують.\n"
                                  "Спочатку видаліть або перенесіть ці місця на інший тариф.";
        return false;
    }
    QSqlQuery q;
    q.prepare("DELETE FROM tariffs WHERE tariff_id = ?");
    q.addBindValue(tariffId);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

// ============== Delete place ==============

bool DatabaseManager::deletePlace(int placeId, QString *errorOut)
{
    // Перевірка: активні сесії
    QSqlQuery chkSess;
    chkSess.prepare("SELECT COUNT(*) FROM sessions WHERE place_id=? AND status='active'");
    chkSess.addBindValue(placeId);
    if (chkSess.exec() && chkSess.next() && chkSess.value(0).toInt() > 0) {
        if (errorOut) *errorOut = "На цьому місці є активна сесія.\nСпочатку завершіть сесію.";
        return false;
    }
    // Перевірка: активні бронювання
    QSqlQuery chkBook;
    chkBook.prepare("SELECT COUNT(*) FROM bookings WHERE place_id=? AND status='active'");
    chkBook.addBindValue(placeId);
    if (chkBook.exec() && chkBook.next() && chkBook.value(0).toInt() > 0) {
        if (errorOut) *errorOut = "На цьому місці є активне бронювання.\nСпочатку скасуйте бронювання.";
        return false;
    }
    QSqlQuery q;
    q.prepare("DELETE FROM places WHERE place_id=?");
    q.addBindValue(placeId);
    if (!q.exec()) { if (errorOut) *errorOut = q.lastError().text(); return false; }
    return true;
}

// ============== Report / Analytics ==============

// Допоміжна: повертає SQL умову для WHERE на основі периоду
static QString periodWhere(const QString &period, const QString &dateCol)
{
    if (period == "day")   return QString("date(%1) = date('now','localtime')").arg(dateCol);
    if (period == "week")  return QString("date(%1) >= date('now','localtime','-7 days')").arg(dateCol);
    if (period == "month") return QString("date(%1) >= date('now','localtime','-30 days')").arg(dateCol);
    return "1=1";  // all
}

double DatabaseManager::reportRevenue(const QString &period)
{
    QSqlQuery q;
    q.exec(QString("SELECT IFNULL(SUM(amount),0) FROM payments WHERE %1")
           .arg(periodWhere(period, "created_at")));
    return q.next() ? q.value(0).toDouble() : 0.0;
}

int DatabaseManager::reportSessionsCount(const QString &period)
{
    QSqlQuery q;
    q.exec(QString("SELECT COUNT(*) FROM sessions WHERE status='completed' AND %1")
           .arg(periodWhere(period, "end_session")));
    return q.next() ? q.value(0).toInt() : 0;
}

double DatabaseManager::reportAvgCheck(const QString &period)
{
    QSqlQuery q;
    q.exec(QString("SELECT IFNULL(AVG(total_price),0) FROM sessions WHERE status='completed' AND %1")
           .arg(periodWhere(period, "end_session")));
    return q.next() ? q.value(0).toDouble() : 0.0;
}

int DatabaseManager::reportClientsCount(const QString &period)
{
    // Кількість унікальних клієнтів що мали сесії за период
    if (period == "all") {
        QSqlQuery q;
        q.exec("SELECT COUNT(*) FROM clients WHERE status='active'");
        return q.next() ? q.value(0).toInt() : 0;
    }
    QSqlQuery q;
    q.exec(QString("SELECT COUNT(DISTINCT client_id) FROM sessions WHERE %1")
           .arg(periodWhere(period, "start_session")));
    return q.next() ? q.value(0).toInt() : 0;
}

QList<QPair<QString,double>> DatabaseManager::reportDailyRevenue(int days)
{
    QList<QPair<QString,double>> result;
    QSqlQuery q;
    q.exec(QString(R"(
        SELECT date(created_at,'localtime') AS d, IFNULL(SUM(amount),0) AS rev
        FROM payments
        WHERE date(created_at,'localtime') >= date('now','localtime','-%1 days')
        GROUP BY d
        ORDER BY d ASC
    )").arg(days));
    while (q.next())
        result.append({q.value(0).toString(), q.value(1).toDouble()});
    return result;
}

QList<TopClientStat> DatabaseManager::reportTopClients(const QString &period, int limit)
{
    QList<TopClientStat> list;
    QSqlQuery q;
    q.exec(QString(R"(
        SELECT
            COALESCE(NULLIF(TRIM(IFNULL(c.first_name,'') || ' ' || IFNULL(c.last_name,'')), ''),
                     IFNULL(c.nickname,'—')) AS name,
            COUNT(s.session_id) AS cnt,
            IFNULL(SUM(s.total_price),0) AS spent
        FROM sessions s
        LEFT JOIN clients c ON c.client_id = s.client_id
        WHERE s.status = 'completed' AND %1
        GROUP BY s.client_id
        ORDER BY spent DESC
        LIMIT %2
    )").arg(periodWhere(period, "s.end_session")).arg(limit));
    while (q.next()) {
        TopClientStat t;
        t.fullName     = q.value(0).toString();
        t.sessionsCount= q.value(1).toInt();
        t.totalSpent   = q.value(2).toDouble();
        list.append(t);
    }
    return list;
}

QList<PlaceStat> DatabaseManager::reportPlaceStats(const QString &period)
{
    QList<PlaceStat> list;
    QSqlQuery q;
    q.exec(QString(R"(
        SELECT
            p.place_number,
            IFNULL(t.tariff_display_name, t.tariff_name) AS tariff,
            COUNT(s.session_id) AS cnt,
            IFNULL(SUM(s.total_price),0) AS rev
        FROM places p
        LEFT JOIN tariffs t  ON t.tariff_id  = p.tariff_id
        LEFT JOIN sessions s ON s.place_id   = p.place_id
                             AND s.status = 'completed' AND %1
        GROUP BY p.place_id
        ORDER BY rev DESC
    )").arg(periodWhere(period, "s.end_session")));
    while (q.next()) {
        PlaceStat ps;
        ps.placeNumber   = q.value(0).toInt();
        ps.tariffName    = q.value(1).toString();
        ps.sessionsCount = q.value(2).toInt();
        ps.totalRevenue  = q.value(3).toDouble();
        list.append(ps);
    }
    return list;
}
