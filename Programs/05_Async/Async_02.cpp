// ===========================================================================
// Async_02.cpp // std::async
// ===========================================================================

#include "../Logger/Logger.h"
#include "../Logger/ScopedTimer.h"

#include <chrono>
#include <future>
#include <iostream>
#include <string>
#include <thread>

namespace {

    void test() {

        Logger::log(std::cout, "Start");

        auto lambda =
            [] {
                Logger::log(std::cout, "thread is running ...");
                std::this_thread::sleep_for(std::chrono::milliseconds{ 7500 });
                Logger::log(std::cout, "thread exits ...");
                return 123;
        };

        std::future<int> futureResult = std::async(std::launch::async, lambda);

        Logger::log(std::cout, "waiting ...");

        std::future_status status{};

        do
        {
            status = futureResult.wait_for(std::chrono::seconds{ 1 });

            switch (status)
            {
            case std::future_status::deferred:
                // can only happen with std::launch::deferred
                Logger::log(std::cout, "Deferred");
                break;
            case std::future_status::timeout:
                Logger::log(std::cout, "Timeout");
                break;
            case std::future_status::ready:
                Logger::log(std::cout, "Ready");
                break;
            }
        } while (status  == std::future_status::timeout);

        auto result = futureResult.get();

        Logger::log(std::cout, "Result: ", result);
    }
}

void async_02()
{
    ScopedTimer watch;

    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
