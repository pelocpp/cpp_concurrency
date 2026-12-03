// ===========================================================================
// Future_01.cpp // Promises and Futures
// ===========================================================================

#include "../Logger/Logger.h"

#include <future>
#include <iostream>
#include <thread>

namespace {

    using namespace std::chrono_literals;

    void doWorkVersion02(std::promise<int> promise) // std::promise is move-only
    {
        Logger::log(std::cout, "Inside Thread ...");

        std::this_thread::sleep_for(5s);

        promise.set_value(123);
    }

    void test() {

        Logger::log(std::cout, "Start");

        std::promise<int> promiseObj;

        std::future<int> futureObj = promiseObj.get_future();

        std::thread t{ doWorkVersion02, std::move(promiseObj) };

        Logger::log(std::cout, "Waiting for Result ...");

        auto result = futureObj.get();
        Logger::log(std::cout, "Result: ", result);

        t.join();
    }
}

void future_promise_01()
{
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
