#pragma once

#include <QString>
#include <QDateTime>
#include <QMetaType>

// Encapsulates a single reading from a sensor
struct SensorMetric {
    QString   name;       // sensor name/identifier
    int       value;      // sensor reading value
    QDateTime timestamp;  // date and time when the data was captured
};

// Register the struct in Qt's meta-object system to allow use in signals/slots
Q_DECLARE_METATYPE(SensorMetric)
