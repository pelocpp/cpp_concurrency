// ===========================================================================
// Async_01.cpp // std::async
// ===========================================================================

#include "../Logger/Logger.h"

#include <chrono>
#include <future>
#include <iostream>
#include <string>
#include <thread>

namespace {

    std::string hello(std::string s) {

        std::this_thread::sleep_for(std::chrono::seconds{ 3 });
        std::string result = "Hello ASync from " + s + ".";
        Logger::log(std::cout, "returning ", result);
        return result;
    }

    class Hello
    {
    public:
        std::string operator() (std::string s) const {
            std::this_thread::sleep_for(std::chrono::seconds{ 3 });
            std::string result = "Hello ASync from " + s + ".";
            Logger::log(std::cout, "returning ", result);
            return result;
        }
    };

    auto helloLambda =
        [](std::string s) {
        std::this_thread::sleep_for(std::chrono::seconds{ 3 });
        std::string result = "Hello ASync from " + s + ".";
        Logger::log(std::cout, "returning ", result);
        return result;
    };

    void test() {

        Logger::log(std::cout, "Start std::async's:");

        // std::async with function
        std::future<std::string> futureFunction =
            std::async(std::launch::async, hello, "function");

        // std::async with callable object
        Hello helloObject;
        std::future<std::string> futureFunctionObject =
            std::async(std::launch::async, helloObject, "callable object");

        // std::async with lambda function
        std::future<std::string> futureLambda =
            std::async(std::launch::async, helloLambda, "lambda");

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
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
