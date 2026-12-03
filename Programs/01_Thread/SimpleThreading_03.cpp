// ===========================================================================
// SimpleThreading_03.cpp
// Simple Threading Demo (4 ways to create threads)
// ===========================================================================

#include "../Logger/Logger.h"

#include <chrono>
#include <cstddef>
#include <iostream>
#include <thread> 
#include <utility>

/*
 *  4 ways to create a thread:
 *
 *  a) Thread with Function
 *  b) Thread with Callable Object
 *  c) Thread with Lambda
 *  d) Thread with Member Function
 */

namespace {

    constexpr std::size_t NumIterations{ 5 };

    void worker(int value, std::size_t iterations) {

        for (std::size_t i{}; i != iterations; ++i) {

            Logger::log(std::cout, "in thread ", value);
            std::this_thread::sleep_for(std::chrono::seconds{ 1 });
        }
        Logger::log(std::cout, "Done.");
    }

    void test_01() {

        std::thread t{ worker, 1, NumIterations };
        t.join();
        Logger::log(std::cout, "Done Version 1.");
    }

    // =======================================================================

    class Runnable {
    private:
        int m_value;
        std::size_t m_iterations;

    public:
        Runnable (int value, std::size_t iterations)
            : m_value{ value }, m_iterations{iterations } {}

        void operator () () const {

            for (std::size_t i{}; i != m_iterations; ++i) {
                Logger::log(std::cout, "in thread ", m_value);
                std::this_thread::sleep_for(std::chrono::seconds{ 1 });
            }
            Logger::log(std::cout, "Done.");
        }
    };

    void test_02() {

        std::thread t { Runnable { 2, NumIterations } };
        t.join();
        Logger::log(std::cout, "Done Version 2.");
    }

    // =======================================================================

    void test_03() {

        int value{ 3 };
        std::size_t iterations{ NumIterations };

        std::thread t {
            [=] () {
                for (std::size_t i{}; i != iterations; ++i) {
                    Logger::log(std::cout, "in thread ", value);
                    std::this_thread::sleep_for(std::chrono::seconds{ 1 });
                }
                Logger::log(std::cout, "Done.");
            }
        };

        t.join();
        Logger::log(std::cout, "Done Version 3.");
    }

    // =======================================================================

    class AnotherRunnable {
    private:
        int m_value;
        std::size_t m_iterations;

    public:
        AnotherRunnable(int value, std::size_t iterations)
            : m_value{ value }, m_iterations{ iterations } {}

        void run() const {

            for (std::size_t i{}; i != m_iterations; ++i) {

                Logger::log(std::cout, "in thread ", m_value);
                std::this_thread::sleep_for(std::chrono::seconds{ 1 });
            }
            Logger::log(std::cout, "Done.");
        }
    };

    void test_04() {

        AnotherRunnable runnable{ 4, NumIterations };
        std::thread t { &AnotherRunnable::run, &runnable };
        t.join();
        Logger::log(std::cout, "Done Version 4.");
    }

    // =======================================================================

    // Hints for Error Handling:
    void test_hints() {

        AnotherRunnable runnable{ 5, NumIterations };

        std::thread t1{ &AnotherRunnable::run, runnable }; // works
        
        AnotherRunnable* pRunnable = new AnotherRunnable{ 5, NumIterations };  // delete is missing

        std::thread t2{ &AnotherRunnable::run, pRunnable }; // works again too

        t1.detach();
        t2.detach();

        Logger::log(std::cout, "Done Version 5.");
    }
}

void simple_threading_03()
{
    test_01();
    test_02();
    test_03();
    test_04();
}

// ===========================================================================
// End-of-File
// ===========================================================================
