#pragma once

namespace Config {

    // Maximum number of records stored in memory for analytics
    constexpr int MAX_ANALYTICS_RECORDS = 10000;

    // Log file directory path
    constexpr const char* LOG_FILES_DIRECTORY = "logs";

    // Log file name prefix (datetime will be appended)
    constexpr const char* LOG_FILE_NAME_PREFIX = "sensor_log_";

    // Log file extension
    constexpr const char* LOG_FILE_EXTENSION = ".txt";

    // Separator written between batches of sensor readings in the log
    constexpr const char* LOG_BATCH_SEPARATOR = "----";

    // Width of the name column in log entries (padded with spaces for alignment)
    constexpr int LOG_NAME_COLUMN_WIDTH = 20;

    // Total simulation duration in milliseconds
    constexpr int SIMULATION_TOTAL_DURATION_MS = 5000;

    // Interval between sensor data generation cycles in milliseconds
    constexpr int SENSOR_DATA_GENERATION_INTERVAL_MS = 500;

    // Minimum sensor reading value (inclusive)
    constexpr int SENSOR_VALUE_MINIMUM = 0;

    // Maximum sensor reading value (inclusive)
    constexpr int SENSOR_VALUE_MAXIMUM = 200;

} // namespace Config
