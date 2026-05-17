cmake_minimum_required(VERSION 3.16)
project(SensorAnalytics VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically run moc on files that need it
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

# Build the sensor library (Sensor, Logger, Analyzer + headers)
add_subdirectory(lib)

# Build the main executable
add_executable(SensorAnalytics src/main.cpp)

# Link against the library; its PUBLIC include path covers all headers
target_link_libraries(SensorAnalytics PRIVATE SensorLib)
