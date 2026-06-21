#include "I2cDriverBus.hpp"

namespace i2c
{

    I2cDriverBus::I2cDriverBus(I2cDriver& driver) :
        driver(driver)
    {

    }

    bool I2cDriverBus::init()
    {
        return driver.i2cInit();
    }

    bool I2cDriverBus::deinit()
    {
        return driver.i2cDeinit();
    }

    bool I2cDriverBus::isInitialized()
    {
        return driver.i2cIsInitialized();
    }

    bool I2cDriverBus::write(std::uint8_t address, const std::uint8_t* data, std::uint16_t dataSize)
    {
        if (nullptr == data)
        {
            return false;
        }

        return driver.i2cWrite(address, data, dataSize);
    }

    bool I2cDriverBus::read(std::uint8_t address, std::uint8_t* data, std::uint16_t dataSize)
    {
        if (nullptr == data)
        {
            return false;
        }

        return driver.i2cRead(address, data, dataSize);
    }

} // namespace i2c
