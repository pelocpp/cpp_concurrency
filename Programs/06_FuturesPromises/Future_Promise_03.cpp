// ===========================================================================
// Future_Promise_01.cpp // Promises and Futures
// ===========================================================================

#include "../Logger/Logger.h"

#include <future>
#include <iostream>

namespace {

    static void test()
    {
        Logger::log(std::cout, "Main: Start ...");

        auto promiseFirstThreadStarted = std::promise<void>{};
        auto promiseFirstSecondStarted = std::promise<void>{};

        auto promiseResult = std::promise<int>{};

        std::shared_future<int> sharedFuture = promiseResult.get_future();   // future -> shared_future

        auto firstFunction = [&promiseFirstThreadStarted, sharedFuture] {

            Logger::log(std::cout, "First Lambda");

            promiseFirstThreadStarted.set_value();

            std::this_thread::sleep_for(std::chrono::seconds{ 2 });

            Logger::log(std::cout, "First Lambda ready to work ...");

            // wait until parameter is set
            auto parameter = sharedFuture.get();
            Logger::log(std::cout, "First Lambda - get returned ", parameter);

            // ... now thread starts to work ...
            std::this_thread::sleep_for(std::chrono::seconds{ 2 });
            Logger::log(std::cout, "End of First Lambda.");
        };

        auto secondFunction = [&promiseFirstSecondStarted, sharedFuture] {

            Logger::log(std::cout, "Second Lambda");

            promiseFirstSecondStarted.set_value();

            std::this_thread::sleep_for(std::chrono::seconds{ 2 });

            Logger::log(std::cout, "Second Lambda ready to work ...");

            // wait until parameter is set
            auto parameter = sharedFuture.get();
            Logger::log(std::cout, "Second Lambda - get returned ", parameter);

            // ... now thread starts to work ...
            std::this_thread::sleep_for(std::chrono::seconds{ 2 });
            Logger::log(std::cout, "End of Second Lambda.");
        };

        Logger::log(std::cout, "Main: starting threads ...");

        // run both lambda expressions asynchronously.
        // (capture the future returned by async()!)
        auto futureObject1 = std::async(std::launch::async, firstFunction);
        auto futureObject2 = std::async(std::launch::async, secondFunction);

        Logger::log(std::cout, "Main: after starting threads ... doing nothing ...");

        std::this_thread::sleep_for(std::chrono::seconds{ 5 });

        Logger::log(std::cout, "Main: waiting upon lambdas ...");

        // wait until both threads have started.
        auto future1 = promiseFirstThreadStarted.get_future();
        auto future2 = promiseFirstSecondStarted.get_future();

        future1.wait();
        future2.wait();

        // both threads are now waiting for the parameter;
        // set the parameter to wake up both of them.
        std::this_thread::sleep_for(std::chrono::seconds{ 2 });

        Logger::log(std::cout, "Main: vor set_value(123) ...");
        promiseResult.set_value(123);
        Logger::log(std::cout, "End of Main");
    }
}

void future_promise_03()
{
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
