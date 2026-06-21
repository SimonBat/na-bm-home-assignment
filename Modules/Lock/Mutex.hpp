#pragma once

namespace lock
{

    /// @brief  Generic mutex interface used to protect shared resources.
    ///
    /// @note   Modules code can implement this interface using std::mutex, FreeRTOS mutexes, or critical sections.
    class Mutex
    {
    public:
        virtual ~Mutex() = default;

        /// @brief  Enter the mutex.
        virtual void lock() = 0;

        /// @brief  Leave the mutex.
        virtual void unlock() = 0;
    };

    /// @brief  Helper that locks on construction and unlocks on destruction.
    ///
    /// @note   This class does not own the mutex object. It only stores a reference to an existing Mutex instance.
    class MutexGuard final
    {
    public:
        /// @brief  Lock the provided mutex object.
        ///
        /// @param  mutexObject     Mutex object to enter.
        explicit MutexGuard(Mutex& mutexObject);

        /// @brief  Unlock the referenced mutex object.
        ~MutexGuard();

        /// @brief  Copying and moving are disabled to prevent double unlock.
        MutexGuard(const MutexGuard&) = delete;
        MutexGuard& operator=(const MutexGuard&) = delete;
        MutexGuard(MutexGuard&&) = delete;
        MutexGuard& operator=(MutexGuard&&) = delete;

    private:
        Mutex& mutex;   ///< Referenced mutex object.
    };

} // namespace lock
