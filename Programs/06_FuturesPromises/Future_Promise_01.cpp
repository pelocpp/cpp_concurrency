// ===========================================================================
// Future_Promise_01.cpp // Promises and Futures
// ===========================================================================

#include "../Logger/Logger.h"

#include <future>
#include <iostream>
#include <thread>

namespace {

    using namespace std::chrono_literals;

    void test_00() {

        // simple demonstration of a data channel between a std::promise and a std::future object

        auto promiseObj = std::promise<int>{};

        auto futureObj = promiseObj.get_future();

        promiseObj.set_value(123);      // take care of 'one-shot semantics'

        auto result = futureObj.get();  // take care of 'one-shot semantics'
    }

    void worker(std::promise<int> promise) // std::promise is move-only
    {
        auto tid = std::this_thread::get_id();

        Logger::log(std::cout, "Thread (", tid, ")");

        std::this_thread::sleep_for(5s);

        promise.set_value(123);
    }

    void test_01()
    {
        auto tid = std::this_thread::get_id();

        Logger::log(std::cout, "Main (", tid, ")");

        auto promiseObj = std::promise<int>{};

        auto futureObj = promiseObj.get_future();

        auto threadObj = std::thread{ worker, std::move(promiseObj) };

        Logger::log(std::cout, "Waiting for Result ...");

        auto result = futureObj.get();
        Logger::log(std::cout, "Result: ", result);

        threadObj.join();
    }
}

void future_promise_01()
{
    test_00();
    test_01();
}

// ===========================================================================
// End-of-File
// ===========================================================================
