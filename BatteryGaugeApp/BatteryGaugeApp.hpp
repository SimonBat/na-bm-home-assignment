#pragma once

#include <cstdint>

#include "Modules/I2c/I2cDriverBus.hpp"
#include "Modules/Lock/StdMutex.hpp"
#include "Modules/BatteryGauge/BatteryGauge.hpp"
#include "Modules/BatteryGauge/Ltc2943/Ltc2943.hpp"

namespace battery_gauge_app
{

    /// @brief  Example application that wires dependencies and uses battery gauges.
    ///
    /// @note   The application owns no dynamically allocated memory.
    ///         All members are stored directly inside the BatteryGaugeApp object.
    class BatteryGaugeApp final
    {
    public:
        /// @brief  Create the application object and wire all dependencies.
        ///
        /// @param  i2c1Driver  I2C driver used by the first LTC2943 instance.
        /// @param  i2c2Driver  I2C driver used by the second LTC2943 instance.
        BatteryGaugeApp(I2cDriver& i2c1Driver, I2cDriver& i2c2Driver);

        /// @brief Execute example application logic.
        void execute();

    private:
        static constexpr std::uint16_t senseResistorMilliohms = 50U;

        /// @brief  Initialize battery gauge driver and set it to automatic ADC mode.
        ///
        /// @param  gauge   Battery gauge interface.
        void initializeGauge(battery_gauge::BatteryGauge& gauge);

        /// @brief  Read example values from one battery gauge driver.
        ///
        /// @param  gauge   Battery gauge interface.
        void readGaugeExample(battery_gauge::BatteryGauge& gauge);

        i2c::I2cDriverBus i2c1Bus;          ///< I2C bus wrapper for I2C peripheral 1.
        i2c::I2cDriverBus i2c2Bus;          ///< I2C bus wrapper for I2C peripheral 2.
        lock::StdMutex i2c1Mutex;           ///< Mutex protecting the first LTC2943 instance.
        lock::StdMutex i2c2Mutex;           ///< Mutex protecting the second LTC2943 instance.
        battery_gauge::Ltc2943 ltc2943I2c1; ///< LTC2943 instance connected to I2C peripheral 1.
        battery_gauge::Ltc2943 ltc2943I2c2; ///< LTC2943 instance connected to I2C peripheral 2.
    };

} // namespace battery_gauge_app
