cmake_minimum_required(VERSION 3.20)

project(ltc2943_battery_gauge LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(battery_gauge
    Drivers/I2c/I2cDriver.cpp
    Modules/I2c/I2cBus.cpp
    Modules/I2c/I2cDriverBus.cpp
    Modules/Lock/Mutex.cpp
    Modules/Lock/StdMutex.cpp
    Modules/BatteryGauge/Ltc2943/Ltc2943.cpp
)

target_include_directories(battery_gauge
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/I2c
        ${CMAKE_CURRENT_SOURCE_DIR}/Modules
)

target_compile_features(battery_gauge PUBLIC cxx_std_17)

add_executable(main
    main.cpp
    BatteryGaugeApp/BatteryGaugeApp.cpp
)

target_link_libraries(main
    PRIVATE
        battery_gauge
)
