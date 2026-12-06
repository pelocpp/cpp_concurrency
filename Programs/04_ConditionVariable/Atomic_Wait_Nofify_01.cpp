// ===========================================================================
// Atomic_Wait_Nofify_01.cpp - Atomic Variable
// ===========================================================================

#include "../Logger/Logger.h"

#include <atomic>
#include <thread>

namespace {

    std::atomic<bool> g_ready{ false };

    void func_01()
    {
        Logger::log(std::cout, "Waiter Thread");

        Logger::log(std::cout, "Before Wait");

        g_ready.wait(false); // blocks, as long  the value is 'false'

        Logger::log(std::cout, "After Wait");
    }

    void func_02()
    {
        Logger::log(std::cout, "Notifier Thread");

        std::this_thread::sleep_for(std::chrono::seconds{ 5 });

        Logger::log(std::cout, "Storing value 'false'");

        g_ready.store(false);  // value unchanged: the waiter wakes up, sees 'false' again and blocks again
        g_ready.notify_one();

        std::this_thread::sleep_for(std::chrono::seconds{ 5 });

        Logger::log(std::cout, "Storing value 'true'");

        g_ready.store(true);
        g_ready.notify_one();

        Logger::log(std::cout, "Done Thread.");
    }
}

void atomic_variable_wait_notify_01()
{
    Logger::log(std::cout, "Start");

    std::thread t1{ func_01 };
    std::thread t2{ func_02 };

    t1.join();
    t2.join();

    Logger::log(std::cout, "Done.");
}

// ===========================================================================
// End-of-File
// ===========================================================================
