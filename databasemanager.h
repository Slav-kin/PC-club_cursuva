#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QList>

// Інформація про місце для дашборду
struct PlaceInfo {
    int     placeId      = 0;
    int     placeNumber  = 0;
    QString tariffName;     // "basic" / "consol" / "pro" / "vip"
    QString displayStatus;  // "free" / "busy" / "booked" / "inactive"
    QString clientNickname; // непорожній, якщо місце зайняте сесією
};

class DatabaseManager {
public:
    static DatabaseManager& instance(); // Singleton патерн
    bool initDatabase();
    bool isOpen() const;

    // Початкове наповнення (тарифи + 20 місць), якщо таблиці порожні
    void seedIfEmpty();
    void debugDump();

    // --- Запити для головної панелі ---
    QList<PlaceInfo> fetchPlaces();
    int    countOccupiedPlaces();   // активні сесії
    int    countActiveClients();    // clients.status = 'active'
    int    countSessionsToday();    // сесії за сьогодні
    double revenueToday();          // сума payments за сьогодні

private:
    DatabaseManager() {}
    QSqlDatabase db;
};



#endif // DATABASEMANAGER_H