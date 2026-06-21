#include <iostream>

#include "BatteryGaugeApp.hpp"

namespace battery_gauge_app
{

    BatteryGaugeApp::BatteryGaugeApp(I2cDriver& i2c1Driver, I2cDriver& i2c2Driver) :
        i2c1Bus(i2c1Driver),
        i2c2Bus(i2c2Driver),
        ltc2943I2c1(i2c1Bus, i2c1Mutex, senseResistorMilliohms),
        ltc2943I2c2(i2c2Bus, i2c2Mutex, senseResistorMilliohms)
    {

    }

    void BatteryGaugeApp::execute()
    {
        // Use the common BatteryGauge interface from this point onward.
        // This keeps the example logic independent from the concrete LTC2943 type.
        battery_gauge::BatteryGauge& batteryGauge1 = ltc2943I2c1;
        battery_gauge::BatteryGauge& batteryGauge2 = ltc2943I2c2;

        // Initialize both battery gauge instances.
        std::cout << "Initializing battery gauges..." << '\n';
        initializeGauge(batteryGauge1);
        initializeGauge(batteryGauge2);

        // Read example values from both battery gauge instances.
        std::cout << "Reading battery gauge 1 example values..." << '\n';
        readGaugeExample(batteryGauge1);
        std::cout << "Reading battery gauge 2 example values..." << '\n';
        readGaugeExample(batteryGauge2);
    }

    void BatteryGaugeApp::initializeGauge(battery_gauge::BatteryGauge& gauge)
    {
        // Initialize the battery gauge through the common interface.
        const auto status = gauge.initialize();

        // Stop configuration if initialization failed.
        if (battery_gauge::Status::operationSuccess != status)
        {
            return;
        }

        // Configure ADC to automatic mode after successful initialization.
        (void)gauge.setAdcMode(battery_gauge::AdcMode::automatic);
    }

    void BatteryGaugeApp::readGaugeExample(battery_gauge::BatteryGauge& gauge)
    {
        // Read all example values through the common BatteryGauge interface.
        const auto adcMode = gauge.getAdcMode();
        const auto alerts = gauge.readAlerts();
        const auto charge = gauge.readAccumulatedCharge();
        const auto temperature = gauge.readTemperature();
        const auto voltage = gauge.readVoltage();
        const auto current = gauge.readCurrent();

         // Use ADC mode value only when the read operation succeeded.
        if (true == adcMode.ok())
        {
            std::cout << "ADC mode: " << static_cast<int>(adcMode.value) << '\n';
        }

        // Use alert flags only when the read operation succeeded.
        if (true == alerts.ok())
        {
            std::cout << "Temperature alert: " << alerts.value.temperature << '\n';
            std::cout << "Voltage alert: " << alerts.value.voltage << '\n';
        }

        // Use accumulated charge value only when the read operation succeeded.
        if (true == charge.ok())
        {
            std::cout << "Accumulated charge: " << charge.value.microampHours << " uAh" << '\n';
        }

        // Use temperature value only when the read operation succeeded.
        if (true == temperature.ok())
        {
            std::cout << "Temperature: " << temperature.value.milliCelsius << " mC" << '\n';
        }

        // Use voltage value only when the read operation succeeded.
        if (true == voltage.ok())
        {
            std::cout << "Voltage: " << voltage.value.millivolts << " mV" << '\n';
        }

        // Use current value only when the read operation succeeded.
        if (true == current.ok())
        {
            std::cout << "Current: " << current.value.milliamps << " mA" << '\n';
        }
    }

} // namespace battery_gauge_app
