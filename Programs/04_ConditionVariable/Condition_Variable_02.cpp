// ===========================================================================
// Condition_Variable_02.cpp - Condition Variable
// ===========================================================================

#include "../Logger/Logger.h"

#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex> 
#include <thread> 

namespace {

    constexpr long NumIterations{ 5 };

    std::mutex dataMutex;

    std::condition_variable condition;

    void function()
    {
        std::thread::id tid{ std::this_thread::get_id() };
        Logger::log(std::cout, "TID:  ", tid);

        std::unique_lock<std::mutex> guard{ dataMutex };
        condition.wait(guard);

        Logger::log(std::cout, "Done Thread ", tid);
    }

    void test()
    {
        std::thread::id mainTID{ std::this_thread::get_id() };
        Logger::log(std::cout, "Begin Main: ", mainTID);

        std::thread t1{ function };
        std::thread t2{ function };

        std::this_thread::sleep_for(std::chrono::seconds{ 2 });

        condition.notify_one();     // demonstrate either this line
        // condition.notify_all();  // or this line

        std::this_thread::sleep_for(std::chrono::seconds{ 2 });
        condition.notify_one();     // and this line

        t1.join();
        t2.join();

        Logger::log(std::cout, "Done Main.");
    }
}

void condition_variable_02()
{
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
