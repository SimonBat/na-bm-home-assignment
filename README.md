# LTC2943 Battery Gauge Assignment

This project implements a small C++ battery gauge driver for the LTC2943 chip.

The `BatteryGauge` class is the common interface for battery gauge devices. The `Ltc2943` class implements this interface, so another similar battery gauge chip could be added later by creating another class with the same interface.

The LTC2943 driver does not use the assignment `I2cDriver` directly. Instead, it uses the `I2cBus` interface, and `I2cDriverBus` connects the provided `I2cDriver` to this interface. This makes the I2C dependency injected and easier to replace.

The driver also uses a `Mutex` interface and `MutexGuard` RAII helper to make driver operations safe when called from multiple tasks or threads.

`BatteryGaugeApp` is only an example application. It creates two LTC2943 instances using different I2C peripherals, initializes them, and reads example values to test the project on a local PC target.

The included `I2cDriver.cpp` is a fake implementation for local PC testing only. `StdMutex` is also used only for local PC testing. In a real embedded project, these parts should be replaced with real platform-specific implementations.

## Project structure

```txt
Drivers/
└── I2c/
    ├── I2cDriver.hpp
    └── I2cDriver.cpp

Modules/
├── I2c/
│   ├── I2cBus.hpp
│   ├── I2cBus.cpp
│   ├── I2cDriverBus.hpp
│   └── I2cDriverBus.cpp
│
├── Lock/
│   ├── Mutex.hpp
│   ├── Mutex.cpp
│   ├── StdMutex.hpp
│   └── StdMutex.cpp
│
└── BatteryGauge/
    ├── BatteryGauge.hpp
    ├── Common/
    │   ├── Result.hpp
    │   └── Units.hpp
    └── Ltc2943/
        ├── Ltc2943.hpp
        └── Ltc2943.cpp

BatteryGaugeApp/
├── BatteryGaugeApp.hpp
└── BatteryGaugeApp.cpp

main.cpp
CMakeLists.txt
```
