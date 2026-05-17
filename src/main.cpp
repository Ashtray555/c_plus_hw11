#include <QCoreApplication>
#include <QTimer>
#include <QRandomGenerator>
#include <QList>
#include <iostream>

#include "Config.hpp"
#include "SensorMetric.hpp"
#include "Sensor.hpp"
#include "Logger.hpp"
#include "Analyzer.hpp"

int main(int argc, char* argv[]) {
    QCoreApplication application(argc, argv);

    // Register SensorMetric in Qt's meta-object system for use in signals/slots
    qRegisterMetaType<SensorMetric>("SensorMetric");

    Logger   logger;
    Analyzer analyzer;

    // Create sensors with descriptive names
    QList<Sensor*> sensorList;
    sensorList.append(new Sensor("Sensor_1", &application));
    sensorList.append(new Sensor("Sensor_2", &application));
    sensorList.append(new Sensor("Sensor_3", &application));

    // Connect each sensor's dataReady signal to both Logger and Analyzer
    for (Sensor* sensor : sensorList) {
        QObject::connect(sensor, &Sensor::dataReady,
                         &logger,   &Logger::writeData);
        QObject::connect(sensor, &Sensor::dataReady,
                         &analyzer, &Analyzer::analyzeData);
    }

    // Simulation timer: triggers all sensors to emit new readings periodically
    QTimer sensorDataGenerationTimer;
    QObject::connect(&sensorDataGenerationTimer, &QTimer::timeout,
                     [&sensorList, &logger]() {
        for (Sensor* sensor : sensorList) {
            const int randomValue =
                Config::SENSOR_VALUE_MINIMUM +
                static_cast<int>(QRandomGenerator::global()->bounded(
                    static_cast<quint32>(
                        Config::SENSOR_VALUE_MAXIMUM - Config::SENSOR_VALUE_MINIMUM + 1
                    )
                ));
            sensor->newData(randomValue);
        }
        logger.writeBatchSeparator();
    });

    // Stop timer: ends the simulation and triggers the analytics report
    QTimer simulationStopTimer;
    simulationStopTimer.setSingleShot(true);
    QObject::connect(&simulationStopTimer, &QTimer::timeout,
                     [&application, &sensorDataGenerationTimer, &analyzer]() {
        sensorDataGenerationTimer.stop();

        std::cout << "\nSimulation completed after "
                  << Config::SIMULATION_TOTAL_DURATION_MS
                  << " ms.\n";

        analyzer.reportPrint();
        application.quit();
    });

    std::cout << "Starting sensor data simulation...\n";
    std::cout << "Duration : " << Config::SIMULATION_TOTAL_DURATION_MS
              << " ms | Interval : " << Config::SENSOR_DATA_GENERATION_INTERVAL_MS
              << " ms\n";
    std::cout << "==========================================\n";

    sensorDataGenerationTimer.start(Config::SENSOR_DATA_GENERATION_INTERVAL_MS);
    simulationStopTimer.start(Config::SIMULATION_TOTAL_DURATION_MS);

    return application.exec();
}
