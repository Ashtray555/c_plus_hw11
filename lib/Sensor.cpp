#include "Sensor.hpp"
#include <QDateTime>

Sensor::Sensor(const QString& sensorName, QObject* parent)
    : QObject(parent)
    , m_sensorName(sensorName)
{}

void Sensor::newData(int value) {
    SensorMetric sensorMetric;
    sensorMetric.name      = m_sensorName;
    sensorMetric.value     = value;
    sensorMetric.timestamp = QDateTime::currentDateTime();

    emit dataReady(sensorMetric);
}

QString Sensor::sensorName() const {
    return m_sensorName;
}
