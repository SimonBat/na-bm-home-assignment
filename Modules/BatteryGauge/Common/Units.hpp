#pragma once

#include <cstdint>

namespace battery_gauge
{

    /// @brief  LTC2943 ADC operating mode.
    ///
    /// @note   These values represent the raw ADC mode field values of the LTC2943 control register bits B[7:6].
    enum class AdcMode : std::uint8_t
    {
        sleep     = 0b00,   ///< 00: ADC sleep mode.
        manual    = 0b01,   ///< 01: Manual conversion mode.
        scan      = 0b10,   ///< 10: Scan mode.
        automatic = 0b11    ///< 11: Automatic mode.
    };

    /// @brief  Pending LTC2943 alert flags.
    struct AlertFlags
    {
        bool temperature;   ///< Temperature alert is pending.
        bool voltage;       ///< Voltage alert is pending.
    };

    /// @brief  Accumulated charge value.
    struct AccumulatedCharge
    {
        std::uint32_t microampHours;    ///< Accumulated charge in microamp-hours.
    };

    /// @brief  Temperature value.
    struct Temperature
    {
        std::int32_t milliCelsius;      ///< Temperature in milli-degrees Celsius.
    };

    /// @brief  Voltage value.
    struct Voltage
    {
        std::uint32_t millivolts;       ///< Voltage in millivolts.
    };

    /// @brief  Current value.
    struct Current
    {
        std::int32_t milliamps;         ///< Current in milliamps.
                                        ///< Positive value means charging current;
                                        ///< negative value means discharging current.
    };

} // namespace battery_gauge
