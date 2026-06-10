#include "logger.h"

#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>

Logger& Logger::instance()
{
    static Logger inst;
    return inst;
}

Logger::Logger()
{
    // Файл кладемо поруч з виконуваним файлом (та ж директорія, що й pcclub.db)
    m_path = QDir::currentPath() + "/pcclub_actions.log";
}

void Logger::log(const QString &action, const QString &details)
{
    QFile file(m_path);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        qDebug() << "Logger: не вдалося відкрити файл:" << m_path;
        return;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    const QString timestamp = QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss");
    const QString line = QString("[%1] [%2] %3").arg(timestamp, action, details);
    out << line << "\n";
    file.close();
}

QStringList Logger::readLast(int count) const
{
    QFile file(m_path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};

    QStringList lines;
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    while (!in.atEnd())
        lines.append(in.readLine());
    file.close();

    // Повертаємо останні count рядків у зворотному порядку (нові зверху)
    QStringList result;
    const int start = qMax(0, lines.size() - count);
    for (int i = lines.size() - 1; i >= start; --i)
        result.append(lines[i]);
    return result;
}

QString Logger::logFilePath() const
{
    return m_path;
}
