// ===========================================================================
// Condition_Variable_01.cpp - Condition Variable
// ===========================================================================

#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex> 
#include <thread> 

#include "../Logger/Logger.h"

namespace {

    std::mutex dataMutex;

    std::condition_variable condition;

    bool data{ false };

    void consume()
    {
        Logger::log(std::cout, "Function Consume:");

        {
            std::unique_lock<std::mutex> guard{ dataMutex };

            condition.wait(
                guard,
                [] () {
                    Logger::log(std::cout, "  ... check for data being present: ", data);
                    return data;
                }
            );
        }

        Logger::log(std::cout, "Data has been consumed ...");

        Logger::log(std::cout, "Done Thread Consumer.");
    }

    void produce()
    {
        Logger::log(std::cout, "Function Produce:");

        // put into comment ... or not
        std::this_thread::sleep_for(std::chrono::milliseconds{ 5000 });

        {
            std::lock_guard<std::mutex> guard{ dataMutex };

            data = true;
        }

        Logger::log(std::cout, "Data has been produced ...");

        condition.notify_one();

        Logger::log(std::cout, "Done Thread Producer.");
    }

    void test()
    {
        Logger::log(std::cout, "Function Main:");

        std::thread t1{ produce };
        std::thread t2{ consume };

        t1.join();
        t2.join();

        Logger::log(std::cout, "Done Main.");
    }
}

void condition_variable_01()
{
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
