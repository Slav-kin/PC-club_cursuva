#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QFrame;
class QPushButton;
struct PlaceInfo;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void refreshDashboard();   // перечитати всі дані з БД та оновити UI

private:
    void setupConnections();
    void setActiveNav(QPushButton *active);
    void clearSeatsGrid();
    QFrame* createSeatCard(const PlaceInfo &p);

    Ui::MainWindow *ui;

};

#endif // MAINWINDOW_H