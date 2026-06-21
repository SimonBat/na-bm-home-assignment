#include <array>

#include "Ltc2943.hpp"

namespace battery_gauge
{

    namespace
    {
        /// @brief  Control register bit position of the ADC mode field.
        constexpr std::uint8_t adcModePosition = 6U;
        /// @brief  Control register mask for ADC mode bits B[7:6].
        constexpr std::uint8_t adcModeMask = (0b11U << adcModePosition);
        /// @brief  Status register mask for pending temperature alert.
        constexpr std::uint8_t temperatureAlertMask = (1U << 4U);
        /// @brief  Status register mask for pending voltage alert.
        constexpr std::uint8_t voltageAlertMask = (1U << 1U);
    } // namespace

    Ltc2943::Ltc2943(i2c::I2cBus& i2cBus,
                     lock::Mutex& mutex,
                     std::uint16_t senseResistorMilliohms,
                     std::uint8_t devAddress) :
                     i2cBus(i2cBus),
                     mutex(mutex),
                     senseResistorMilliohms(senseResistorMilliohms),
                     devAddress(devAddress)
    {

    }

    Status Ltc2943::initialize()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        // Initialize the injected I2C bus if it is not already initialized.
        if (false == i2cBus.isInitialized())
        {
            if (false == i2cBus.init())
            {
                return Status::i2cDriverError;
            }
        }

        std::uint8_t controlRegister = 0U;
        // Read control register to verify that the LTC2943 responds on the I2C bus.
        if (false == readRegister8Bits(Register::control, controlRegister))
        {
            return Status::i2cDriverError;
        }

        return Status::operationSuccess;
    }

    Status Ltc2943::setAdcMode(AdcMode mode)
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        std::uint8_t controlRegister = 0U;
        // Read current control register value because only ADC mode bits B[7:6] should be changed.
        // Other control register bits must be preserved.
        if (false == readRegister8Bits(Register::control, controlRegister))
        {
            return Status::i2cDriverError;
        }

        // Convert raw AdcMode value into control register bit position B[7:6].
        const std::uint8_t encodedMode = static_cast<std::uint8_t>(static_cast<std::uint8_t>(mode) << adcModePosition);

        // Clear old ADC mode bits B[7:6], then set the new ADC mode bits.
        controlRegister = static_cast<std::uint8_t>((controlRegister & static_cast<std::uint8_t>(~adcModeMask)) | encodedMode);

        // Write updated control register value back to the chip.
        if (false == writeRegister8Bits(Register::control, controlRegister))
        {
            return Status::i2cDriverError;
        }

        return Status::operationSuccess;
    }

    Result<AdcMode> Ltc2943::getAdcMode()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        std::uint8_t controlRegister = 0U;
        // Read current control register value because ADC mode is stored in control register bits B[7:6].
        if (false == readRegister8Bits(Register::control, controlRegister))
        {
            return {Status::i2cDriverError, AdcMode::sleep};
        }

        // Extract ADC mode bits B[7:6] and move them back to raw enum position.
        const std::uint8_t rawMode = static_cast<std::uint8_t>((controlRegister & adcModeMask) >> adcModePosition);

        return {Status::operationSuccess, static_cast<AdcMode>(rawMode)};
    }

    Result<AlertFlags> Ltc2943::readAlerts()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        std::uint8_t statusRegister = 0U;

        if (false == readRegister8Bits(Register::status, statusRegister))
        {
            const AlertFlags alerts{false, false};
            return {Status::i2cDriverError, alerts};
        }

        const AlertFlags alerts{
            (0U != (statusRegister & temperatureAlertMask)),
            (0U != (statusRegister & voltageAlertMask))
        };

        return {Status::operationSuccess, alerts};
    }

    Result<AccumulatedCharge> Ltc2943::readAccumulatedCharge()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        constexpr std::uint16_t dataSize = 2U;
        std::array<std::uint8_t, dataSize> data{};

        // Read accumulated charge register pair: MSB and LSB.
        if (false == readRegisters(Register::accumulatedChargeMsb, data.data(), dataSize))
        {
            return {Status::i2cDriverError, AccumulatedCharge{0U}};
        }

        // Combine MSB and LSB register bytes into one raw 16-bit value.
        const std::uint16_t rawValue = makeUint16(data[0], data[1]);

        std::uint8_t controlRegister = 0U;

        // Read control register because the accumulated charge conversion depends on the configured prescaler value.
        if (false == readRegister8Bits(Register::control, controlRegister))
        {
            return {Status::i2cDriverError, AccumulatedCharge{0U}};
        }

        // Sense resistor value is required for current conversion.
        // A zero value would cause division by zero.
        if (0U == senseResistorMilliohms)
        {
            return {Status::invalidArgument, AccumulatedCharge{0U}};
        }

        // Decode charge prescaler M from control register bits.
        const std::uint16_t prescaler = decodePrescaler(controlRegister);

        // Datasheet formula: qLSB = 0.340 mAh * (50 mOhm / Rsense) * (M / 4096).
        // Returned as microamp-hours.
        const std::uint64_t numerator = static_cast<std::uint64_t>(rawValue) * 340U * 50U * prescaler;
        const std::uint64_t denominator = static_cast<std::uint64_t>(senseResistorMilliohms) * 4096U;
        // Convert raw accumulated charge register value to microamp-hours.
        const std::uint32_t microampHours = static_cast<std::uint32_t>(numerator / denominator);

        return {Status::operationSuccess, AccumulatedCharge{microampHours}};
    }

    Result<Temperature> Ltc2943::readTemperature()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        constexpr std::uint16_t dataSize = 2U;
        std::array<std::uint8_t, dataSize> data{};

        // Read temperature register pair: MSB and LSB.
        if (false == readRegisters(Register::temperatureMsb, data.data(), dataSize))
        {
            return {Status::i2cDriverError, Temperature{0}};
        }

        // Combine MSB and LSB register bytes into one raw 16-bit value.
        const std::uint16_t rawValue = makeUint16(data[0], data[1]);

        // Convert raw temperature value to milliKelvin.
        // Datasheet formula: T[K] = 510 * raw / 65535.
        const std::int32_t milliKelvin = static_cast<std::int32_t>((static_cast<std::uint64_t>(rawValue) * 510000U) / 65535U);

        return {
            Status::operationSuccess,
            Temperature{(milliKelvin - 273150)} //< Convert milliKelvin to milliCelsius.
        };
    }

    Result<Voltage> Ltc2943::readVoltage()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        constexpr std::uint16_t dataSize = 2U;
        std::array<std::uint8_t, dataSize> data{};

        // Read voltage register pair: MSB and LSB.
        if (false == readRegisters(Register::voltageMsb, data.data(), dataSize))
        {
            return {Status::i2cDriverError, Voltage{0U}};
        }

        // Combine MSB and LSB register bytes into one raw 16-bit value.
        const std::uint16_t rawValue = makeUint16(data[0], data[1]);

        // Convert raw voltage value to millivolts.
        // Datasheet formula: V = 23.6 V * raw / 65535.
        const std::uint32_t millivolts = (static_cast<std::uint32_t>(rawValue) * 23600U) / 65535U;

        return {Status::operationSuccess, Voltage{millivolts}};
    }

    Result<Current> Ltc2943::readCurrent()
    {
        // Lock the driver for this scope. Automatically unlocked when guard goes out of scope.
        lock::MutexGuard guard(mutex);

        // Sense resistor value is required for current conversion.
        // A zero value would cause division by zero.
        if (0U == senseResistorMilliohms)
        {
            return {Status::invalidArgument, Current{0}};
        }

        constexpr std::uint16_t dataSize = 2U;
        std::array<std::uint8_t, dataSize> data{};

        // Read current register pair: MSB and LSB.
        if (false == readRegisters(Register::currentMsb, data.data(), dataSize))
        {
            return {Status::i2cDriverError, Current{0}};
        }

        // Combine MSB and LSB register bytes into one raw 16-bit value.
        const std::uint16_t rawValue = makeUint16(data[0], data[1]);

        // Convert raw current value to signed offset around the zero-current point.
        // Raw value 32767 represents approximately zero current.
        const std::int32_t centered = static_cast<std::int32_t>(rawValue) - 32767;
        // I[A] = (60 mV / Rsense[mOhm]) * ((raw - 32767) / 32767).
        // Since mV / mOhm = A, multiply by 1000 to return mA.
        const std::int64_t numerator = static_cast<std::int64_t>(60000) * centered;
        const std::int64_t denominator = static_cast<std::int64_t>(senseResistorMilliohms) * 32767;

        // Convert the scaled signed current value to milliamps.
        return {
            Status::operationSuccess,
            Current{static_cast<std::int32_t>(numerator / denominator)}
        };
    }

    std::uint16_t Ltc2943::makeUint16(std::uint8_t msb, std::uint8_t lsb)
    {
        // Shift MSB into the upper 8 bits and combine it with LSB.
        return (static_cast<std::uint16_t>((static_cast<std::uint16_t>(msb) << 8U) | lsb));
    }

    std::uint16_t Ltc2943::decodePrescaler(std::uint8_t control)
    {
        // Extract prescaler bits B[5:3] from the control register.
        const std::uint8_t bits = static_cast<std::uint8_t>((control >> 3U) & 0b111U);

        // Convert raw prescaler bits to the LTC2943 prescaler multiplier M.
        switch (bits)
        {
            case 0b000U: return 1U;
            case 0b001U: return 4U;
            case 0b010U: return 16U;
            case 0b011U: return 64U;
            case 0b100U: return 256U;
            case 0b101U: return 1024U;
            case 0b110U: return 4096U;
            case 0b111U: return 4096U;
            default:     return 4096U;
        }
    }

    bool Ltc2943::readRegister8Bits(Register reg, std::uint8_t& value)
    {
        // Read one byte from the selected LTC2943 register.
        // The read value is stored in the reference parameter.
        return readRegisters(reg, &value, 1U);
    }

    bool Ltc2943::writeRegister8Bits(Register reg, std::uint8_t value)
    {
        constexpr std::uint16_t dataSize = 2U;
        // LTC2943 register write format:
        // first byte = register address,
        // second byte = value to write into that register.
        const std::array<std::uint8_t, dataSize> data{static_cast<std::uint8_t>(reg), value};

        // Write register address and register value to the chip.
        return i2cBus.write(devAddress, data.data(), dataSize);
    }

    bool Ltc2943::readRegisters(Register startReg, std::uint8_t* data, std::uint16_t dataSize)
    {
        if (nullptr == data)
        {
            return false;
        }

        // Convert strongly typed register enum value to raw register address byte.
        const std::uint8_t registerAddress = static_cast<std::uint8_t>(startReg);

        // LTC2943 register read format:
        // first write register address to start reading from,
        // then read one or more bytes starting from that register.
        return i2cBus.writeRead(devAddress, &registerAddress, 1U, data, dataSize);
    }

} // namespace battery_gauge
