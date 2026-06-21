#pragma once

#include <cstdint>

namespace battery_gauge
{

    /// @brief  Operation status returned by battery gauge driver methods.
    enum class Status : std::uint8_t
    {
        operationSuccess    = 0U,   ///< Operation completed successfully.
        invalidArgument     = 1U,   ///< Invalid argument or invalid configuration value.
        i2cDriverError      = 2U,   ///< I2C communication failed.
    };

    /// @brief  Result of an operation that returns a value.
    ///
    /// @note   Contains both the operation status and the returned value.
    ///         The value is valid only when status is Status::operationSuccess.
    template <typename ValueType>
    struct Result
    {
        Status status;      ///< Status of the operation.
        ValueType value;    ///< Value returned by the operation. Valid only when status is Status::operationSuccess.

        /// @brief  Checks whether the operation completed successfully.
        ///
        /// @return true if status is Status::operationSuccess, false otherwise.
        constexpr bool ok() const
        {
            return (Status::operationSuccess == status);
        }
    };

} // namespace battery_gauge
