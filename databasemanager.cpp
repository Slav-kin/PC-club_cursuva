#include "databasemanager.h"
#include <QDebug>
#include <QSqlError>
#include <QVariant>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

bool DatabaseManager::initDatabase() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("pcclub.db"); // файл створюється автоматично
    if (!db.open()) {
        qDebug() << "Помилка відкриття БД!";
        return false;
    }
    // Створення таблиць якщо не існують
    QSqlQuery query;
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS tariffs (
            tariff_id   INTEGER PRIMARY KEY AUTOINCREMENT,
            tariff_name TEXT CHECK(tariff_name IN ('basic','consol','pro','vip')) NOT NULL,
            tariff_price REAL NOT NULL,
            tariff_configuration TEXT
        )
    )");
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS clients (
            client_id  INTEGER PRIMARY KEY AUTOINCREMENT,
            first_name TEXT,
            last_name  TEXT,
            nickname   TEXT UNIQUE,
            email      TEXT UNIQUE,
            phone      TEXT UNIQUE,
            balance    REAL DEFAULT 0.00,
            status     TEXT CHECK(status IN ('active','inactive')) DEFAULT 'active'
        )
    )");
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS places (
            place_id     INTEGER PRIMARY KEY AUTOINCREMENT,
            place_number INTEGER UNIQUE NOT NULL,
            status       TEXT CHECK(status IN ('active','inactive','booked')) DEFAULT 'active',
            tariff_id    INTEGER NOT NULL,
            FOREIGN KEY (tariff_id) REFERENCES tariffs(tariff_id) ON DELETE RESTRICT
        )
    )");
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS bookings (
            book_id             INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id           INTEGER NOT NULL,
            place_id            INTEGER NOT NULL,
            book_time           TEXT NOT NULL,
            book_length_minutes INTEGER NOT NULL,
            status              TEXT CHECK(status IN ('active','cancel','completed','client_did_not_come')) DEFAULT 'active',
            created_at          TEXT DEFAULT (datetime('now')),
            FOREIGN KEY (client_id) REFERENCES clients(client_id) ON DELETE CASCADE,
            FOREIGN KEY (place_id)  REFERENCES places(place_id)   ON DELETE CASCADE
        )
    )");
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS sessions (
            session_id        INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id         INTEGER NOT NULL,
            place_id          INTEGER NOT NULL,
            tariff_id         INTEGER NOT NULL,
            start_session     TEXT DEFAULT (datetime('now')),
            expected_end_time TEXT,
            end_session       TEXT,
            status            TEXT CHECK(status IN ('active','inactive','completed')) DEFAULT 'active',
            game_account      TEXT CHECK(game_account IN ('own','club')) DEFAULT 'club',
            total_price       REAL DEFAULT 0.00,
            FOREIGN KEY (client_id) REFERENCES clients(client_id) ON DELETE CASCADE,
            FOREIGN KEY (place_id)  REFERENCES places(place_id)   ON DELETE CASCADE,
            FOREIGN KEY (tariff_id) REFERENCES tariffs(tariff_id) ON DELETE RESTRICT
        )
    )");
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS payments (
            payment_id INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id  INTEGER NOT NULL,
            amount     REAL NOT NULL,
            type       TEXT CHECK(type IN ('deposit','session','booking')),
            created_at TEXT DEFAULT (datetime('now')),
            FOREIGN KEY (client_id) REFERENCES clients(client_id)
        )
    )");
    qDebug() << "БД успішно ініціалізована!";
    return true;
}

bool DatabaseManager::isOpen() const {
    return db.isOpen();
}

// =====================================================================
//                Початкове наповнення (тарифи + 20 місць)
// =====================================================================
void DatabaseManager::seedIfEmpty() {
    QSqlQuery q;

    // --- тарифи ---
    q.exec("SELECT COUNT(*) FROM tariffs");
    int tariffCount = 0;
    if (q.next()) tariffCount = q.value(0).toInt();
    if (tariffCount == 0) {
        q.exec("INSERT INTO tariffs (tariff_name, tariff_price) VALUES ('basic',  50.0)");
        q.exec("INSERT INTO tariffs (tariff_name, tariff_price) VALUES ('consol', 80.0)");
        q.exec("INSERT INTO tariffs (tariff_name, tariff_price) VALUES ('pro',   100.0)");
        q.exec("INSERT INTO tariffs (tariff_name, tariff_price) VALUES ('vip',   150.0)");
    }

    // --- місця: 5 basic + 5 consol + 5 pro + 5 vip ---
    q.exec("SELECT COUNT(*) FROM places");
    int placeCount = 0;
    if (q.next()) placeCount = q.value(0).toInt();
    if (placeCount == 0) {
        auto tariffIdByName = [&](const QString &name) {
            QSqlQuery t;
            t.prepare("SELECT tariff_id FROM tariffs WHERE tariff_name = ?");
            t.addBindValue(name);
            t.exec();
            return t.next() ? t.value(0).toInt() : 0;
        };

        const int basic  = tariffIdByName("basic");
        const int consol = tariffIdByName("consol");
        const int pro    = tariffIdByName("pro");
        const int vip    = tariffIdByName("vip");

        auto addPlace = [&](int number, int tariffId) {
            QSqlQuery ins;
            ins.prepare("INSERT INTO places (place_number, tariff_id) VALUES (?, ?)");
            ins.addBindValue(number);
            ins.addBindValue(tariffId);
            ins.exec();
        };

        for (int i = 1;  i <= 5;  ++i) addPlace(i,      basic);
        for (int i = 6;  i <= 10; ++i) addPlace(i,      consol);
        for (int i = 11; i <= 15; ++i) addPlace(i,      pro);
        for (int i = 16; i <= 20; ++i) addPlace(i,      vip);
    }
}
QList<PlaceInfo> DatabaseManager::fetchPlaces() {
    QList<PlaceInfo> list;
    QSqlQuery q;

    const bool ok = q.exec(R"(
        SELECT
            p.place_id,
            p.place_number,
            p.status        AS place_status,
            t.tariff_name   AS tariff_name,
            c.nickname      AS active_nickname,
            b.book_id       AS active_booking_id
        FROM places p
        LEFT JOIN tariffs  t ON t.tariff_id  = p.tariff_id
        LEFT JOIN sessions s ON s.place_id   = p.place_id AND s.status = 'active'
        LEFT JOIN clients  c ON c.client_id  = s.client_id
        LEFT JOIN bookings b ON b.place_id   = p.place_id AND b.status = 'active'
        ORDER BY p.place_number
    )");

    if (!ok) {
        qDebug() << "fetchPlaces error:" << q.lastError().text();
        return list;
    }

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
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM sessions WHERE status = 'active'");
    return q.next() ? q.value(0).toInt() : 0;
}

int DatabaseManager::countActiveClients() {
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM clients WHERE status = 'active'");
    return q.next() ? q.value(0).toInt() : 0;
}

int DatabaseManager::countSessionsToday() {
    QSqlQuery q;
    q.exec("SELECT COUNT(*) FROM sessions WHERE date(start_session) = date('now','localtime')");
    return q.next() ? q.value(0).toInt() : 0;
}

double DatabaseManager::revenueToday() {
    QSqlQuery q;
    q.exec("SELECT IFNULL(SUM(amount), 0) FROM payments WHERE date(created_at) = date('now','localtime')");
    return q.next() ? q.value(0).toDouble() : 0.0;
}

void DatabaseManager::debugDump() {
    QSqlQuery q;

    qDebug() << "==================== DB DUMP ====================";

    qDebug() << "--- TARIFFS ---";
    q.exec("SELECT tariff_id, tariff_name, tariff_price FROM tariffs");
    while (q.next())
        qDebug() << q.value(0).toInt() << q.value(1).toString() << q.value(2).toDouble();

    qDebug() << "--- PLACES ---";
    q.exec("SELECT place_id, place_number, status, tariff_id FROM places");
    while (q.next())
        qDebug() << "id:" << q.value(0).toInt()
                 << "#" << q.value(1).toInt()
                 << "status:" << q.value(2).toString()
                 << "tariff_id:" << q.value(3).toInt();

    qDebug() << "--- CLIENTS ---";
    q.exec("SELECT client_id, nickname, status FROM clients");
    while (q.next())
        qDebug() << q.value(0).toInt() << q.value(1).toString() << q.value(2).toString();

    qDebug() << "--- ACTIVE SESSIONS ---";
    q.exec("SELECT session_id, client_id, place_id, status FROM sessions WHERE status='active'");
    while (q.next())
        qDebug() << "session" << q.value(0).toInt()
                 << "client" << q.value(1).toInt()
                 << "place"  << q.value(2).toInt();

    qDebug() << "==================================================";
}