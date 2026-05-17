#pragma once

#include <QObject>
#include "SensorMetric.hpp"

// Represents a single sensor that emits readings via signal
class Sensor : public QObject {
    Q_OBJECT

public:
    explicit Sensor(const QString& sensorName, QObject* parent = nullptr);

    // Updates sensor data with a new value and emits dataReady signal
    void newData(int value);

    // Returns the name of this sensor
    QString sensorName() const;

signals:
    void dataReady(const SensorMetric& sensorMetric);

private:
    QString m_sensorName;
};
