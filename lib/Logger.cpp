#include "Logger.hpp"
#include "Config.hpp"
#include <QDateTime>
#include <QDir>
#include <iostream>

Logger::Logger(QObject* parent)
    : QObject(parent)
{
    QDir().mkpath(Config::LOG_FILES_DIRECTORY);

    m_logFile.setFileName(buildLogFilePath());

    if (!m_logFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning("Logger: Failed to open log file: %s",
                 qPrintable(m_logFile.fileName()));
    } else {
        m_logStream.setDevice(&m_logFile);
    }
}

Logger::~Logger() {
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
}

void Logger::writeData(const SensorMetric& sensorMetric) {
    writeToConsoleAndFile(formatLogEntry(sensorMetric));
}

void Logger::writeBatchSeparator() {
    writeToConsoleAndFile(Config::LOG_BATCH_SEPARATOR);
}

QString Logger::buildLogFilePath() const {
    const QString dateTimeString =
        QDateTime::currentDateTime().toString("yyyy-MM-dd_HH-mm-ss-zzz");

    return QString("%1/%2%3%4")
        .arg(Config::LOG_FILES_DIRECTORY)
        .arg(Config::LOG_FILE_NAME_PREFIX)
        .arg(dateTimeString)
        .arg(Config::LOG_FILE_EXTENSION);
}

QString Logger::formatLogEntry(const SensorMetric& sensorMetric) const {
    const QString timestampColumn =
        sensorMetric.timestamp.toString("yyyy-MM-dd HH:mm:ss");

    const QString nameColumn =
        QString("name=%1").arg(sensorMetric.name)
                          .leftJustified(Config::LOG_NAME_COLUMN_WIDTH);

    const QString valueColumn =
        QString("value=%1").arg(sensorMetric.value);

    return QString("%1 | %2 | %3")
        .arg(timestampColumn)
        .arg(nameColumn)
        .arg(valueColumn);
}

void Logger::writeToConsoleAndFile(const QString& text) {
    std::cout << text.toStdString() << "\n";

    if (m_logFile.isOpen()) {
        m_logStream << text << "\n";
        m_logStream.flush();
    }
}
