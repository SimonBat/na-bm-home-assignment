#pragma once

#include "Drivers/I2c/I2cDriver.hpp"
#include "I2cBus.hpp"

namespace i2c
{

    /// @brief  I2C bus implementation backed by the assignment-provided I2cDriver.
    ///
    /// @note   This class connects the generic I2cBus interface to the concrete assignment I2cDriver interface.
    class I2cDriverBus final : public I2cBus
    {
    public:
        /// @brief  Create an I2C bus wrapper around an existing I2cDriver.
        ///
        /// @param  driver  Existing I2cDriver instance.
        explicit I2cDriverBus(I2cDriver& driver);

        /// @brief  Initialize the underlying I2cDriver.
        ///
        /// @return true if initialization succeeded, false otherwise.
        bool init() override;

        /// @brief  Deinitialize the underlying I2cDriver.
        ///
        /// @return true if deinitialization succeeded, false otherwise.
        bool deinit() override;

        /// @brief  Check whether the underlying I2cDriver is initialized.
        ///
        /// @return true if the driver is initialized, false otherwise.
        bool isInitialized() override;

        /// @brief  Write data to an I2C device using I2cDriver::i2cWrite().
        ///
        /// @param  address     7-bit I2C device address.
        /// @param  data        Pointer to the data buffer to write.
        /// @param  dataSize    Number of bytes to write.
        ///
        /// @return true if the write operation succeeded, false otherwise.
        bool write(std::uint8_t address, const std::uint8_t* data, std::uint16_t dataSize) override;

        /// @brief  Read data from an I2C device using I2cDriver::i2cRead().
        ///
        /// @param  address     7-bit I2C device address.
        /// @param  data        Pointer to the destination buffer.
        /// @param  dataSize    Number of bytes to read.
        ///
        /// @return true if the read operation succeeded, false otherwise.
        bool read(std::uint8_t address, std::uint8_t* data, std::uint16_t dataSize) override;

    private:
        I2cDriver& driver;  ///< Referenced assignment-provided I2C driver.
    };

} // namespace i2c
