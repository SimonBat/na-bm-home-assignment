#include "Mutex.hpp"

namespace lock
{

    MutexGuard::MutexGuard(Mutex& mutexObject) :
        mutex(mutexObject)
    {
        mutex.lock();
    }

    MutexGuard::~MutexGuard()
    {
        mutex.unlock();
    }

} // namespace lock
