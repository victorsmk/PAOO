#include <l1/demos.hpp>
#include <l1/sync.hpp>
#include <l1/tasks.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace paoo {

namespace {

void joinAll(std::vector<std::thread>& threads)
{
    for (auto& t : threads)
        t.join();
    threads.clear();
}

// load + store are two separate steps, so other threads can get in between
void increment(std::atomic<int>& counter)
{
    const int value = counter.load();
    std::this_thread::yield();
    counter.store(value + 1);
}

} // namespace

void demoThreads()
{
    std::cout << std::endl << "=== Threads, semaphores, RAII ===" << std::endl;

    const int threadCount = 4;
    const int iterations = 1000;
    std::vector<std::thread> threads;

    // 1) Without a mutex: updates get lost
    std::atomic<int> unprotected(0);
    for (int i = 0; i < threadCount; ++i)
        threads.emplace_back([&] {
            for (int k = 0; k < iterations; ++k)
                increment(unprotected);
        });
    joinAll(threads);

    // 2) With an RAII mutex lock
    std::atomic<int> guarded(0);
    std::mutex mutex;
    for (int i = 0; i < threadCount; ++i)
        threads.emplace_back([&] {
            for (int k = 0; k < iterations; ++k)
            {
                sync::LockGuard lock(mutex);
                increment(guarded);
            }                              // unlocked automatically
        });
    joinAll(threads);

    std::cout << "expected " << threadCount * iterations
              << ", without mutex " << unprotected.load()
              << ", with mutex " << guarded.load() << std::endl;

    // 3) Semaphore: at most 2 threads work at the same time
    sync::Semaphore semaphore(2);
    int active = 0;
    int maxActive = 0;
    for (int i = 0; i < 6; ++i)
        threads.emplace_back([&] {
            sync::SemaphoreGuard slot(semaphore);
            {
                sync::LockGuard lock(mutex);
                maxActive = std::max(maxActive, ++active);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
            {
                sync::LockGuard lock(mutex);
                --active;
            }
        });
    joinAll(threads);
    std::cout << "semaphore(2), 6 threads: max active = " << maxActive << std::endl;

    // 4) Smart pointers: shared ownership between main and the threads
    std::vector<std::shared_ptr<tasks::ITask>> work;
    work.push_back(std::make_shared<tasks::SumTask>("t1", 1000, 2));
    work.push_back(std::make_shared<tasks::SquareSumTask>("t2", 1000, 2));

    for (const auto& task : work)
        threads.emplace_back([task] { task->run(); });   // the thread holds its own shared_ptr
    joinAll(threads);

    for (const auto& task : work)
        std::cout << task->describe() << " = " << task->result()
                  << ", use_count = " << task.use_count() << std::endl;

    // weak_ptr observes without owning
    std::weak_ptr<tasks::ITask> observer = work.front();
    work.clear();
    std::cout << "weak_ptr expired after the owners are gone: " << observer.expired() << std::endl;
}

} // namespace paoo