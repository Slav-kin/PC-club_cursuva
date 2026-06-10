#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QFrame;
class QPushButton;
class QTimer;
struct PlaceInfo;
struct ClientInfo;
struct SessionInfo;
struct BookingInfo;
struct PlaceFullInfo;
struct TariffInfo;
struct TopClientStat;
struct PlaceStat;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Dashboard
    void refreshDashboard();

    // Clients
    void refreshClients();
    void onAddClientClicked();
    void onEditClient(int clientId);
    void onSearchTextChanged(const QString &text);

    // Sessions
    void refreshSessions();
    void onNewSessionClicked();
    void onEndSession(int sessionId);

    // Bookings
    void refreshBookings();
    void onNewBookingClicked();
    void onCancelBooking(int bookingId);

    // Places
    void refreshPlaces();
    void onAddPlaceClicked();
    void onEditPlace(int placeId);
    void onDeletePlace(int placeId);

    // Tariffs
    void refreshTariffs();
    void onAddTariffClicked();
    void onEditTariff(int tariffId);
    void onDeleteTariff(int tariffId);

    // Report
    void refreshReport();
    void onReportPeriodChanged();

private:
    void setupConnections();
    void setActivePage(int pageIndex, QPushButton *navButton);
    void clearLayout(class QLayout *layout);

    // Методи створення рядків (НЕ slots — тут правильне місце)
    QFrame* createSeatCard(const PlaceInfo &p);
    QFrame* createClientRow(const ClientInfo &c);
    QFrame* createSessionRow(const SessionInfo &s);
    QFrame* createBookingRow(const BookingInfo &b);
    QFrame* createPlaceCard(const PlaceFullInfo &p);
    QFrame* createTariffCard(const TariffInfo &t);
    QString activePeriod() const;

    Ui::MainWindow *ui;
    QTimer *sessionsRefreshTimer = nullptr;
};

#endif // MAINWINDOW_H
