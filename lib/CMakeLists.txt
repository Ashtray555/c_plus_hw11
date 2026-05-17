add_library(SensorLib STATIC
    Sensor.cpp
    Logger.cpp
    Analyzer.cpp
)

target_link_libraries(SensorLib PUBLIC Qt6::Core)

# Export this directory so consumers (src/) can #include headers without a path prefix
target_include_directories(SensorLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
