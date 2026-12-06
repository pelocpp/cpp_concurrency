// ===========================================================================
// Async_01.cpp // std::async
// ===========================================================================

#include "../Logger/Logger.h"
#include "../Logger/ScopedTimer.h"

#include <chrono>
#include <future>
#include <iostream>
#include <string>
#include <thread>

namespace {

    std::string helloFunction(std::string s) {

        std::this_thread::sleep_for(std::chrono::seconds{ 3 });
        std::string result = "Hello std::async from " + s + ".";
        Logger::log(std::cout, "returning ", result);
        return result;
    }

    class Hello
    {
    public:
        std::string operator() (std::string s) const {
            std::this_thread::sleep_for(std::chrono::seconds{ 3 });
            std::string result = "Hello std::async from " + s + ".";
            Logger::log(std::cout, "returning ", result);
            return result;
        }
    };

    inline const auto helloLambda =
        [](std::string s) {
        std::this_thread::sleep_for(std::chrono::seconds{ 3 });
        std::string result = "Hello std::async from " + s + ".";
        Logger::log(std::cout, "returning ", result);
        return result;
    };

    void test() {

        Logger::log(std::cout, "Start std::async's:");

        // std::launch::async forces a new thread. With the default policy the
        // implementation may choose std::launch::deferred, which would run the task
        // lazily inside get() and defeat the purpose of this demo.
        
        // Arguments are copied into the task. The string literals decay to
        // const char* (they have static storage, so nothing can dangle) and are
        // converted to std::string when the task runs.

        // std::async with function
        std::future<std::string> futureFunction =
            std::async(std::launch::async, helloFunction, "function");

        // std::async with function object
        Hello helloObject;
        std::future<std::string> futureFunctionObject =
            std::async(std::launch::async, helloObject, "function object");

        // std::async with lambda function
        std::future<std::string> futureLambda =
            std::async(std::launch::async, helloLambda, "lambda");

        // get() blocks until the result is ready. The three tasks run concurrently,
        // so the total time is about 3 seconds, not 9.
        // Note: the "returning ..." lines may appear in any order, but we
        // collect the results in a fixed order here.

        auto result1 = futureFunction.get();
        Logger::log(std::cout, "result1: ", result1);

        auto result2 = futureFunctionObject.get();
        Logger::log(std::cout, "result2: ", result2);

        auto result3 = futureLambda.get();
        Logger::log(std::cout, "result3: ", result3);
    }
}

void async_01() 
{
    ScopedTimer watch;

    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
