// ===========================================================================
// Future_Promise_01.cpp // Promises and Futures
// ===========================================================================

#include "../Logger/Logger.h"

#include <future>
#include <iostream>
#include <thread>

// ===========================================================================
// Simple demo of class std::shared_future<>

namespace {

    void test()
    {
        Logger::log(std::cout, "Start.");

        auto provider = std::promise<int>{};

        std::shared_future<int> shared = provider.get_future();   // future -> shared_future

        std::vector<std::jthread> runners;

        // start a new thread, taking a copy of the future object
        runners.emplace_back(
            [shared] () {
                // block until the promise is fulfilled
                int value = shared.get();

                auto tid = std::this_thread::get_id();
                Logger::log(std::cout, "Thread ", tid, ": Got result ", value);
            }
        );

        // start a new thread, taking a copy of the future object
        runners.emplace_back(
            [shared] () {
                // block until the promise is fulfilled
                int value = shared.get();

                auto tid = std::this_thread::get_id();
                Logger::log(std::cout, "Thread ", tid, ": Got result ", value);
            } 
        );

        std::this_thread::sleep_for(std::chrono::seconds{ 5 });

        // fulfill the promise
        provider.set_value(123);

        std::this_thread::sleep_for(std::chrono::seconds{ 2 });

        Logger::log(std::cout, "Done.");
    
        // runners joins here, before the function returns
    }
}

void future_promise_02()
{
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
