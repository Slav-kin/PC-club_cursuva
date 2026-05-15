#include "databasemanager.h"
#include <QDebug>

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