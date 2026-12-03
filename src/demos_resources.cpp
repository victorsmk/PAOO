#include <l1/demos.hpp>
#include <l1/buffer.hpp>
#include <l1/sync.hpp>
#include <l1/tracker.hpp>

#include <iostream>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <type_traits>

namespace paoo
{

    namespace
    {

        void fail() { throw std::runtime_error("something went wrong"); }

        void rawPointerUse()
        {
            Buffer *p = new Buffer("raw", 100);
            fail();
            delete p; // never reached -> leak
        }

        void raiiUse()
        {
            std::unique_ptr<Buffer> p(new Buffer("owned", 100));
            fail(); // p is destroyed during stack unwinding
        }

        // Item 14, reference counting: the mutex is unlocked when the LAST copy dies
        class SharedLock
        {
        public:
            explicit SharedLock(std::mutex &mutex)
                : mutex_(&mutex, [](std::mutex *m)
                         { m->unlock(); })
            {
                mutex.lock();
            }

            long owners() const { return mutex_.use_count(); }

        private:
            std::shared_ptr<std::mutex> mutex_;
        };

    } // namespace

    void demoResourceManagement()
    {
        std::cout << std::endl
                  << "=== Resource management (Items 13, 14) ===" << std::endl;

        // Item 13: use objects to manage resources
        resetCounters();
        try
        {
            rawPointerUse();
        }
        catch (const std::runtime_error &)
        {
        }
        std::cout << "raw pointer + exception: live blocks = " << liveBlocks() << " (leak)" << std::endl;

        resetCounters();
        try
        {
            raiiUse();
        }
        catch (const std::runtime_error &)
        {
        }
        std::cout << "unique_ptr + exception:  live blocks = " << liveBlocks() << std::endl;

        // choose the copying behavior
        // 1) forbid copying
        static_assert(!std::is_copy_constructible<sync::LockGuard>::value, "locks are not copyable");

        // 2) reference counting
        std::mutex mutex;
        {
            SharedLock first(mutex);
            SharedLock second(first);
            std::cout << "SharedLock owners = " << second.owners() << std::endl;
        }
        const bool released = mutex.try_lock();
        std::cout << "mutex released after the last owner: " << released << std::endl;
        if (released)
            mutex.unlock();

        // 3) deep copy: Buffer's copy constructor (see demoCopyConstructor)
        // 4) transfer ownership: Buffer's move operations and std::unique_ptr
        std::unique_ptr<Buffer> a(new Buffer("moved", 3));
        std::unique_ptr<Buffer> b(std::move(a));
        std::cout << "after moving unique_ptr: source empty = " << (a == nullptr) << std::endl;
    }

} // namespace paoo