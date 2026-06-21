#include "I2cBus.hpp"

namespace i2c
{

    bool I2cBus::writeRead(std::uint8_t address,
                           const std::uint8_t* writeData, std::uint16_t writeDataSize,
                           std::uint8_t* readData, std::uint16_t readDataSize)
    {
        if ((nullptr == writeData) || (nullptr == readData))
        {
            return false;
        }

        return (write(address, writeData, writeDataSize) && read(address, readData, readDataSize));
    }

} // namespace i2c
