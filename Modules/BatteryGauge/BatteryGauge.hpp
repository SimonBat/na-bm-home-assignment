#pragma once

#include "Common/Result.hpp"
#include "Common/Units.hpp"

namespace battery_gauge
{

    /// @brief  Standard battery gauge interface.
    ///
    /// @note   Similar battery gauge chips can implement this interface so application
    ///         code can use them through a common API.
    class BatteryGauge
    {
    public:
        virtual ~BatteryGauge() = default;

        /// @brief  Initialize the battery gauge driver.
        ///
        /// @return Operation status.
        virtual Status initialize() = 0;

        /// @brief  Set ADC operating mode.
        ///
        /// @param  mode    New ADC operating mode.
        ///
        /// @return Operation status.
        virtual Status setAdcMode(AdcMode mode) = 0;

        /// @brief  Get current ADC operating mode.
        ///
        /// @return ADC operating mode result.
        virtual Result<AdcMode> getAdcMode() = 0;

        /// @brief  Read pending alert flags.
        ///
        /// @return Alert flags result.
        virtual Result<AlertFlags> readAlerts() = 0;

        /// @brief  Read accumulated charge value.
        ///
        /// @return Accumulated charge result.
        virtual Result<AccumulatedCharge> readAccumulatedCharge() = 0;

        /// @brief  Read temperature value.
        ///
        /// @return Temperature result.
        virtual Result<Temperature> readTemperature() = 0;

        /// @brief  Read voltage value.
        ///
        /// @return Voltage result.
        virtual Result<Voltage> readVoltage() = 0;

        /// @brief  Read current value.
        ///
        /// @return Current result.
        virtual Result<Current> readCurrent() = 0;
    };

} // namespace battery_gauge
