#include "I2cDriver.hpp"

/// @brief  Fake (only for local PC builds) I2C driver implementation for the I2C driver interface provided by the assignment.
///
/// @note   This file provides a fake I2cDriver implementation for local PC builds, examples, and simple compile/link testing.

bool I2cDriver::i2cInit(void)
{
    return true;
}

bool I2cDriver::i2cDeinit(void)
{
    return true;
}

bool I2cDriver::i2cIsInitialized(void)
{
    return true;
}

bool I2cDriver::i2cRead(uint8_t address, uint8_t *data, uint16_t dataSize)
{
    (void)address;

    if (nullptr == data)
    {
        return false;
    }

    for (uint16_t index = 0U; index < dataSize; ++index)
    {
        data[index] = 0U;
    }

    return true;
}

bool I2cDriver::i2cWrite(uint8_t address, const uint8_t *data, uint16_t dataSize)
{
    (void)address;

    if (nullptr == data)
    {
        return false;
    }

    (void)dataSize;

    return true;
}
