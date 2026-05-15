#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>

class DatabaseManager {
public:
    static DatabaseManager& instance(); // Singleton патерн
    bool initDatabase();
    bool isOpen() const;

private:
    DatabaseManager() {}
    QSqlDatabase db;
};

#endif // DATABASEMANAGER_H
