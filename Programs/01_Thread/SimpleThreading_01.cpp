// ===========================================================================
// SimpleThreading_01.cpp
// Simple Threading Demo (std::thread basics / join)
// ===========================================================================

#include "../Logger/Logger.h"

#include <chrono>
#include <cstddef>
#include <iostream>
#include <thread> 

namespace {

    /*
     *  std::thread basics
     */

    constexpr std::size_t NumIterations{ 5 };

    void function(int value) {

        std::thread::id tid{ std::this_thread::get_id() };
        Logger::log(std::cout, "tid:  ", tid);

        for (std::size_t i{}; i != NumIterations; ++i) {
            Logger::log(std::cout, "in thread ", value);
            std::this_thread::sleep_for(std::chrono::seconds{ 1 });
        }

        Logger::log(std::cout, "Done Thread.");
    }

    void test() {

        Logger::log(std::cout, "Begin");

        std::thread::id mainTID{ std::this_thread::get_id() };
        Logger::log(std::cout, "main: ", mainTID);

        std::thread t1{ function, 1 };
        std::thread t2{ function, 2 };

        t1.join();
        t2.join();

        Logger::log(std::cout, "Done.");
    }
}

void simple_threading_01()
{
    test();
}

// ===========================================================================
// End-of-File
// ===========================================================================
