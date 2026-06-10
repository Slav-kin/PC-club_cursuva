#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QStringList>
#include <QList>
#include <QPair>

struct PlaceInfo {
    int     placeId      = 0;
    int     placeNumber  = 0;
    QString tariffName;
    QString displayStatus;
    QString clientNickname;
};

struct ClientInfo {
    int     id = 0;
    QString firstName, lastName, nickname, email, phone;
    double  balance = 0.0;
    QString status;
};

struct SessionInfo {
    int     id              = 0;
    int     clientId        = 0;
    QString clientFullName;
    int     placeNumber     = 0;
    QString startSessionRaw;  // "yyyy-MM-dd HH:mm:ss"
    QString endSessionRaw;
    QString status;           // "active" / "completed" / "inactive"
    QString gameAccount;      // "own" / "club"
    double  totalPrice      = 0.0;
    double  tariffPrice     = 0.0;
};

struct PlaceForCombo {
    int     placeId      = 0;
    int     placeNumber  = 0;
    int     tariffId     = 0;
    QString tariffName;
    double  tariffPrice  = 0.0;
    bool    isFree       = true;
};

// ← НОВИЙ struct для бронювань
struct BookingInfo {
    int     id                = 0;
    int     clientId          = 0;
    QString clientFullName;
    int     placeNumber       = 0;
    QString bookTimeRaw;       // "yyyy-MM-dd HH:mm:ss"
    int     bookLengthMinutes = 0;
    QString status;            // "active" / "cancel" / "completed" / "client_did_not_come"
};

// Розширена інформація про місце для сторінки "Місця"
// Повна інформація про тариф для сторінки "Тарифи"
struct TariffInfo {
    int     id           = 0;
    QString name;        // внутрішній ключ
    QString displayName;
    double  price        = 0.0;
    QStringList features;
    int     placesCount  = 0;
};

// Для сторінки Звід
struct TopClientStat {
    QString fullName;
    int     sessionsCount = 0;
    double  totalSpent    = 0.0;
};

struct PlaceStat {
    int     placeNumber   = 0;
    QString tariffName;
    int     sessionsCount = 0;
    double  totalRevenue  = 0.0;
};

struct PlaceFullInfo {
    int     placeId       = 0;
    int     placeNumber   = 0;
    QString placeStatus;      // "active" / "inactive" / "booked"
    int     tariffId      = 0;
    QString tariffName;       // "basic" / "consol" / "pro" / "vip"
    double  tariffPrice   = 0.0;
    QString cpu;
    QString gpu;
    QString ram;
    QString storage;
    bool    hasActiveSess = false;  // чи є активна сесія зараз
};

class DatabaseManager {
public:
    static DatabaseManager& instance();
    bool initDatabase();
    bool isOpen() const;
    void seedIfEmpty();
    void debugDump();

    // Dashboard
    QList<PlaceInfo> fetchPlaces();
    int    countOccupiedPlaces();
    int    countActiveClients();
    int    countSessionsToday();
    double revenueToday();

    // Clients
    QList<ClientInfo> fetchClients(const QString &search = QString());
    bool insertClient(const ClientInfo &c, QString *errorOut = nullptr);
    bool updateClient(const ClientInfo &c, QString *errorOut = nullptr);

    // Sessions
    QList<SessionInfo> fetchSessions();
    int    countActiveSessions();
    int    countTotalSessionsToday();
    double earnedToday();
    bool   createSession(int clientId, int placeId, int tariffId,
                         const QString &gameAccount,
                         QString *errorOut = nullptr);
    bool   endSession(int sessionId, QString *errorOut = nullptr);

    // ← НОВІ методи для бронювань
    QList<BookingInfo> fetchBookings();
    int  countActiveBookings();
    int  countSoonBookings();      // розпочнуться в наступні 30 хв
    int  countTotalBookings();
    bool createBooking(int clientId, int placeId,
                       const QString &bookTime, int lengthMinutes,
                       QString *errorOut = nullptr);
    bool cancelBooking(int bookingId, QString *errorOut = nullptr);

    // Places
    QList<PlaceFullInfo> fetchPlacesFullInfo();
    bool insertPlace(int placeNumber, int tariffId, QString *errorOut = nullptr);
    bool updatePlace(int placeId, int placeNumber, int tariffId,
                     const QString &status, QString *errorOut = nullptr);
    bool updateTariffConfig(int tariffId, const QString &cpu, const QString &gpu,
                            const QString &ram, const QString &storage,
                            QString *errorOut = nullptr);

    // Tariffs
    QList<TariffInfo> fetchTariffs();
    bool insertTariff(const QString &name, const QString &displayName,
                      double price, const QStringList &features,
                      QString *errorOut = nullptr);
    bool updateTariff(int tariffId, const QString &displayName,
                      double price, const QStringList &features,
                      QString *errorOut = nullptr);
    bool deleteTariff(int tariffId, QString *errorOut = nullptr);

    // Delete place
    bool deletePlace(int placeId, QString *errorOut = nullptr);

    // Report / analytics
    // period: "day" | "week" | "month" | "all"
    double              reportRevenue(const QString &period);
    int                 reportSessionsCount(const QString &period);
    double              reportAvgCheck(const QString &period);
    int                 reportClientsCount(const QString &period);
    QList<QPair<QString,double>> reportDailyRevenue(int days = 14); // дата→дохід
    QList<TopClientStat>         reportTopClients(const QString &period, int limit = 5);
    QList<PlaceStat>             reportPlaceStats(const QString &period);

    QList<PlaceForCombo> fetchPlacesForCombo();

private:
    DatabaseManager() {}
    QSqlDatabase db;
};

#endif // DATABASEMANAGER_H
