#pragma once

#include <cstdint>

/// @brief  This file represents the I2C driver interface provided by the assignment.

class I2cDriver
{
public:
    enum Id : std::uint8_t {
        id1,
        id2,
        id3,
    };

    I2cDriver(Id id) : id(id) {}
    ~I2cDriver() {}

    /**
    * @brief    Initialize I2C peripheral.
    *
    * @return   Initialization result.
    * @retval   0   Failed
    * @retval   1   Success
    */
    bool i2cInit(void);

    /**
    * @brief    De'initialize I2C peripheral.
    *
    * @return   Deinitialization result.
    * @retval   0   Failed
    * @retval   1   Success
    */
    bool i2cDeinit(void);

    /**
    * @brief    Checks if I2C is initialized
    *
    * @return   Check result.
    * @retval   0   Not initialized
    * @retval   1   Initialized
    */
    bool i2cIsInitialized(void);

    /**
    * @brief    Read data from I2C device to @a data.
    *
    * @param    address     7 bits I2C address.
    * @param    data        Pointer to data buffer where read data will be stored.
    * @param    dataSize    Data buffer size.
    *
    * @return   Read result.
    * @retval   0   Failed.
    * @retval   1   Success
    */
    bool i2cRead(uint8_t address, uint8_t *data, uint16_t dataSize);

    /**
    * @brief    Write @a data to I2C device
    *
    * @param    address     7 bits I2C address.
    * @param    data        Pointer to data to write
    * @param    dataSize    Data to write size.
    *
    * @return   Write result.
    * @retval   0   Failed.
    * @retval   1   Success
    */
    bool i2cWrite(uint8_t address, const uint8_t *data, uint16_t dataSize);

private:
    Id id = Id::id1;
};
