#pragma once

#include <cstdint>

#include "Modules/BatteryGauge/BatteryGauge.hpp"
#include "Modules/I2c/I2cBus.hpp"
#include "Modules/Lock/Mutex.hpp"

namespace battery_gauge
{

    /// @brief LTC2943 battery gas gauge driver.
    class Ltc2943 final : public BatteryGauge
    {
    public:
        /// @brief  Default 7-bit I2C address of the LTC2943.
        static constexpr std::uint8_t defaultAddress = 0x64U;

        /// @brief  Create an LTC2943 driver instance.
        ///
        /// @param  i2cBus                  Injected I2C bus interface.
        /// @param  mutex                   Injected mutex used to protect driver operations.
        /// @param  senseResistorMilliohms  Sense resistor value in milliohms.
        /// @param  devAddress              7-bit LTC2943 I2C address.
        Ltc2943(i2c::I2cBus& i2cBus,
                lock::Mutex& mutex,
                std::uint16_t senseResistorMilliohms,
                std::uint8_t devAddress = defaultAddress);

        /// @brief  Initialize the LTC2943 driver.
        ///
        /// @note   If the injected I2C bus is not initialized, this function initializes it.
        ///         It also reads the control register to verify that I2C communication with the chip is possible.
        ///
        /// @return Operation status.
        Status initialize() override;

        /// @brief  Set LTC2943 ADC operating mode.
        ///
        /// @param  mode    New ADC operating mode.
        ///
        /// @return Operation status.
        Status setAdcMode(AdcMode mode) override;

        /// @brief  Get current LTC2943 ADC operating mode.
        ///
        /// @return ADC operating mode result.
        Result<AdcMode> getAdcMode() override;

        /// @brief  Read pending LTC2943 alert flags.
        ///
        /// @note   Reading the LTC2943 status register clears pending status bits.
        ///
        /// @return Alert flags result.
        Result<AlertFlags> readAlerts() override;

        /// @brief  Read accumulated charge value.
        ///
        /// @return Accumulated charge result.
        Result<AccumulatedCharge> readAccumulatedCharge() override;

        /// @brief  Read temperature value.
        ///
        /// @return Temperature result.
        Result<Temperature> readTemperature() override;

        /// @brief  Read voltage value.
        ///
        /// @return Voltage result.
        Result<Voltage> readVoltage() override;

        /// @brief  Read current value.
        ///
        /// @return Current result.
        Result<Current> readCurrent() override;

    private:
        /// @brief LTC2943 register addresses used by this driver.
        enum class Register : std::uint8_t
        {
            status                  = 0x00U,    ///< Status register.
            control                 = 0x01U,    ///< Control register.
            accumulatedChargeMsb    = 0x02U,    ///< Accumulated charge MSB register.
            voltageMsb              = 0x08U,    ///< Voltage MSB register.
            currentMsb              = 0x0EU,    ///< Current MSB register.
            temperatureMsb          = 0x14U,    ///< Temperature MSB register.
        };

        /// @brief  Create a 16-bit value from two 8-bit register bytes.
        ///
        /// @param  msb     Most significant byte (MSB).
        /// @param  lsb     Least significant byte (LSB).
        ///
        /// @return Combined 16-bit value.
        static std::uint16_t makeUint16(std::uint8_t msb, std::uint8_t lsb);

        /// @brief  Decode charge prescaler value from the LTC2943 control register.
        ///
        /// @param  control     Raw control register value.
        ///
        /// @return Decoded prescaler multiplier.
        static std::uint16_t decodePrescaler(std::uint8_t control);

        /// @brief  Read one 8-bit LTC2943 register.
        ///
        /// @param  reg     Register address.
        /// @param  value   Destination for the read register value.
        ///
        /// @return true if the read operation succeeded, false otherwise.
        bool readRegister8Bits(Register reg, std::uint8_t& value);

        /// @brief  Write one 8-bit LTC2943 register.
        ///
        /// @param  reg     Register address.
        /// @param  value   Value to write.
        ///
        /// @return true if the write operation succeeded, false otherwise.
        bool writeRegister8Bits(Register reg, std::uint8_t value);

        /// @brief  Read one or more consecutive LTC2943 registers.
        ///
        /// @param  startReg    First register address to read from.
        /// @param  data        Destination buffer.
        /// @param  dataSize    Number of bytes to read.
        ///
        /// @return true if the read operation succeeded, false otherwise.
        bool readRegisters(Register startReg, std::uint8_t* data, std::uint16_t dataSize);

        i2c::I2cBus& i2cBus;                    ///< Injected I2C bus interface.
        lock::Mutex& mutex;                     ///< Injected mutex for thread/task safety.
        std::uint16_t senseResistorMilliohms;   ///< Sense resistor value in milliohms.
        std::uint8_t devAddress;                ///< 7-bit LTC2943 I2C address.
};

} // namespace battery_gauge
