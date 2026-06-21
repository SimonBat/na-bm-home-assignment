#pragma once

#include <mutex>

#include "Mutex.hpp"

namespace lock
{

    /// @brief  Mutex implementation based on std::mutex.
    ///
    /// @note   This implementation is intended only for local PC builds and tests.
    ///         For MCU targets, a specific mutex implementation must be used instead.
    class StdMutex final : public Mutex
    {
        public:
            void lock() override;
            void unlock() override;

        private:
            std::mutex mutex;   ///< Standard mutex used by the PC/test implementation.
    };

} // namespace lock
