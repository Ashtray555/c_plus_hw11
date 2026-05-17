#pragma once

#include <QObject>
#include <QMap>
#include <QList>
#include "SensorMetric.hpp"

// Collects sensor readings and computes statistical analytics on demand
class Analyzer : public QObject {
    Q_OBJECT

public:
    explicit Analyzer(QObject* parent = nullptr);

    // Prints max, min, average and median for each sensor and all sensors combined
    void reportPrint() const;

public slots:
    // Stores the incoming sensor metric for later analysis
    void analyzeData(const SensorMetric& sensorMetric);

private:
    // Per-sensor storage of raw recorded values
    struct SensorDataRecord {
        QString    sensorName;
        QList<int> recordedValues;
    };

    // Computed statistics for a set of values
    struct AnalyticsResult {
        int    maxValue;
        int    minValue;
        double averageValue;
        double medianValue;
        int    totalRecordsCount;
    };

    QMap<QString, SensorDataRecord> m_sensorDataMap;
    int                             m_totalStoredRecordsCount;

    // Computes statistics over a list of integer values
    AnalyticsResult computeStatistics(const QList<int>& values) const;

    // Prints the analytics result for a named sensor to the console
    void printSensorAnalytics(const QString& sensorName,
                              const AnalyticsResult& result) const;
};
