#pragma once

#include <cstdint>

namespace i2c
{

    /// @brief  Generic I2C bus interface.
    ///
    /// @note   This interface is used by modules that need I2C communication, 
    ///         but should not depend directly on a concrete low-level I2C driver.
    class I2cBus
    {
    public:
        virtual ~I2cBus() = default;

        /// @brief  Initialize the I2C bus.
        ///
        /// @return true if initialization succeeded, false otherwise.
        virtual bool init() = 0;

        /// @brief  Deinitialize the I2C bus.
        ///
        /// @return true if deinitialization succeeded, false otherwise.
        virtual bool deinit() = 0;

        /// @brief  Check whether the I2C bus is initialized.
        ///
        /// @return true if the bus is initialized, false otherwise.
        virtual bool isInitialized() = 0;

        /// @brief  Write data to an I2C device.
        ///
        /// @param  address     7-bit I2C device address.
        /// @param  data        Pointer to the data buffer to write.
        /// @param  dataSize    Number of bytes to write.
        ///
        /// @return true if the write operation succeeded, false otherwise.
        virtual bool write(std::uint8_t address, const std::uint8_t* data, std::uint16_t dataSize) = 0;

        /// @brief  Read data from an I2C device.
        ///
        /// @param  address     7-bit I2C device address.
        /// @param  data        Pointer to the destination buffer.
        /// @param  dataSize    Number of bytes to read.
        ///
        /// @return true if the read operation succeeded, false otherwise.
        virtual bool read(std::uint8_t address, std::uint8_t* data, std::uint16_t dataSize) = 0;

        /// @brief  Write data to an I2C device and then read data from it.
        ///
        /// @note   The default implementation performs write() followed by read().
        ///         Driver-specific implementations may override this method to use a
        ///         true repeated-start transaction when supported by the underlying driver.
        ///
        /// @param  address         7-bit I2C device address.
        /// @param  writeData       Pointer to the data buffer to write first.
        /// @param  writeDataSize   Number of bytes to write.
        /// @param  readData        Pointer to the destination read buffer.
        /// @param  readDataSize    Number of bytes to read.
        ///
        /// @return true if both operations succeeded, false otherwise.
        virtual bool writeRead(std::uint8_t address,
                               const std::uint8_t* writeData, std::uint16_t writeDataSize,
                               std::uint8_t* readData, std::uint16_t readDataSize);
    };

} // namespace i2c
