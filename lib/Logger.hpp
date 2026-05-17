#pragma once

#include <QObject>
#include <QFile>
#include <QTextStream>
#include "SensorMetric.hpp"

// Logs sensor data to the console and to a timestamped file.
// Each application run creates a new log file.
class Logger : public QObject {
    Q_OBJECT

public:
    explicit Logger(QObject* parent = nullptr);
    ~Logger();

    // Writes the log batch separator (e.g. "----") to console and file
    void writeBatchSeparator();

public slots:
    // Formats and logs a sensor metric to console and file
    void writeData(const SensorMetric& sensorMetric);

private:
    QFile       m_logFile;
    QTextStream m_logStream;

    // Builds a unique log file path based on the current date and time
    QString buildLogFilePath() const;

    // Formats a SensorMetric into the expected log line format
    QString formatLogEntry(const SensorMetric& sensorMetric) const;

    // Writes text to both the console and the log file
    void writeToConsoleAndFile(const QString& text);
};
