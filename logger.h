#ifndef LOGGER_H
#define LOGGER_H

#include <QString>
#include <QStringList>

class Logger
{
public:
    // Singleton
    static Logger& instance();

    // Записати подію у файл
    void log(const QString &action, const QString &details = {});

    // Прочитати останні N рядків для відображення у UI
    QStringList readLast(int count = 50) const;

    // Шлях до файлу логу
    QString logFilePath() const;

private:
    Logger();
    QString m_path;
};

// ── Зручні макроси для різних категорій ──────────────────────────────────────
#define LOG_CLIENT(d)   Logger::instance().log("Клієнт",     d)
#define LOG_SESSION(d)  Logger::instance().log("Сесія",      d)
#define LOG_BOOKING(d)  Logger::instance().log("Бронювання", d)
#define LOG_PLACE(d)    Logger::instance().log("Місце",      d)
#define LOG_TARIFF(d)   Logger::instance().log("Тариф",      d)

#endif // LOGGER_H
