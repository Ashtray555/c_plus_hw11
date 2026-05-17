#include "Analyzer.hpp"
#include "Config.hpp"
#include <algorithm>
#include <numeric>
#include <iostream>

Analyzer::Analyzer(QObject* parent)
    : QObject(parent)
    , m_totalStoredRecordsCount(0)
{}

void Analyzer::analyzeData(const SensorMetric& sensorMetric) {
    if (m_totalStoredRecordsCount >= Config::MAX_ANALYTICS_RECORDS) {
        return;
    }

    SensorDataRecord& sensorRecord = m_sensorDataMap[sensorMetric.name];
    sensorRecord.sensorName = sensorMetric.name;
    sensorRecord.recordedValues.append(sensorMetric.value);
    ++m_totalStoredRecordsCount;
}

void Analyzer::reportPrint() const {
    if (m_sensorDataMap.isEmpty()) {
        std::cout << "No sensor data available for analysis.\n";
        return;
    }

    std::cout << "\n========== Sensor Analytics Report ==========\n";

    QList<int> allSensorsValues;

    for (const SensorDataRecord& sensorRecord : m_sensorDataMap) {
        const AnalyticsResult result =
            computeStatistics(sensorRecord.recordedValues);
        printSensorAnalytics(sensorRecord.sensorName, result);
        allSensorsValues.append(sensorRecord.recordedValues);
    }

    std::cout << "\n--- Combined (All Sensors) ---\n";
    const AnalyticsResult combinedResult = computeStatistics(allSensorsValues);
    printSensorAnalytics("All Sensors", combinedResult);

    std::cout << "=============================================\n\n";
}

Analyzer::AnalyticsResult
Analyzer::computeStatistics(const QList<int>& values) const {
    AnalyticsResult result{};
    result.totalRecordsCount = values.size();

    if (values.isEmpty()) {
        return result;
    }

    result.maxValue = *std::max_element(values.cbegin(), values.cend());
    result.minValue = *std::min_element(values.cbegin(), values.cend());

    const long long valuesSum =
        std::accumulate(values.cbegin(), values.cend(), 0LL);
    result.averageValue = static_cast<double>(valuesSum) / values.size();

    QList<int> sortedValues = values;
    std::sort(sortedValues.begin(), sortedValues.end());

    const int count = sortedValues.size();
    if (count % 2 == 0) {
        result.medianValue =
            (sortedValues[count / 2 - 1] + sortedValues[count / 2]) / 2.0;
    } else {
        result.medianValue = sortedValues[count / 2];
    }

    return result;
}

void Analyzer::printSensorAnalytics(const QString& sensorName,
                                    const AnalyticsResult& result) const {
    std::cout << "\nSensor  : " << sensorName.toStdString() << "\n";
    std::cout << "  Records : " << result.totalRecordsCount  << "\n";
    std::cout << "  Max     : " << result.maxValue           << "\n";
    std::cout << "  Min     : " << result.minValue           << "\n";
    std::cout << "  Average : " << result.averageValue       << "\n";
    std::cout << "  Median  : " << result.medianValue        << "\n";
}
