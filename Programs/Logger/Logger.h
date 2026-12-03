// ===========================================================================
// Logger.h
// ===========================================================================

#pragma once

#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>
#include <map>
#include <mutex>
#include <syncstream>
#include <thread> 

class Logger {
public:
    static void enableLogging(bool enable)
    {
        s_loggingEnabled = enable;
    }

    static bool isLoggingEnabled()
    {
        return s_loggingEnabled;
    }

private:
    template<typename ... TArgs>
    static void logInternal(std::ostream& os, TArgs&& ...args)
    {
        std::osyncstream syncStream{ os };
        ((syncStream << getPrefix() << '\t') << ... << std::forward<TArgs>(args)) << '\n';
    }

public:
    // log conditionally
    template<typename ... TArgs>
    static void log(std::ostream& os, TArgs&& ...args)
    {
        if (!s_loggingEnabled)
            return;

        logInternal(os, std::forward<TArgs>(args)...);
    }

    // log unconditionally
    template<typename ... TArgs>
    static void logAbs(std::ostream& os, TArgs&& ...args)
    {
        logInternal(os, std::forward<TArgs>(args)...);
    }

    static std::size_t readableTID(const std::thread::id id)
    {
        std::lock_guard<std::mutex> guard{ s_mutexIds };
        auto [it, inserted] = s_mapIds.try_emplace(id, s_nextIndex + 1);
        if (inserted) {
            ++s_nextIndex;
        }
        return it->second;
    }

    static void startWatch() {
        s_begin = std::chrono::steady_clock::now();
    }

    static void stopWatchMilli(std::ostream& os) {
        std::chrono::steady_clock::time_point end{ std::chrono::steady_clock::now() };
        auto duration{ std::chrono::duration_cast<std::chrono::milliseconds>(end - s_begin).count() };
        os << getPrefix() << '\t' << "Elapsed time: " << duration << " [milliseconds]" << std::endl;
    }

    static void stopWatchMicro(std::ostream& os) {
        std::chrono::steady_clock::time_point end{ std::chrono::steady_clock::now() };
        auto duration{ std::chrono::duration_cast<std::chrono::microseconds>(end - s_begin).count() };
        os << getPrefix() << '\t' << "Elapsed time: " << duration << " [microseconds]" << std::endl;
    }

private:
    static std::string getPrefix()
    {
        std::thread::id currentThreadId{ std::this_thread::get_id() };
        std::size_t tid{ readableTID(currentThreadId) };
        return "[" + std::to_string(tid) + "]: ";
    }

    // Inline static definitions to avoid missing-symbol linker errors
    // when this header is included in multiple translation units;
    // requires C++20 due to std::osyncstream,
    inline static std::chrono::steady_clock::time_point s_begin;
    inline static std::atomic<bool> s_loggingEnabled{ true };
    inline static std::mutex s_mutexIds;
    inline static std::map<std::thread::id, std::size_t> s_mapIds;
    inline static std::size_t s_nextIndex{ 0 };
};

// ===========================================================================
// End-of-File
// ===========================================================================
