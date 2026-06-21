#include "StdMutex.hpp"

namespace lock
{

    void StdMutex::lock()
    {
        mutex.lock();
    }

    void StdMutex::unlock()
    {
        mutex.unlock();
    }

} // namespace lock
