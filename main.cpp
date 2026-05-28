#include "mainwindow.h"
#include "databasemanager.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    DatabaseManager::instance().initDatabase();
    DatabaseManager::instance().seedIfEmpty();   // <-- одноразово заповнить таблиці тестовими даними

    DatabaseManager::instance().initDatabase();
    DatabaseManager::instance().seedIfEmpty();
    DatabaseManager::instance().debugDump();

    MainWindow w;
    w.show();
    return a.exec();
}