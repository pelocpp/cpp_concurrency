// ===========================================================================
// BlockingQueueEx.h
// ===========================================================================

#pragma once

#include "../Logger/Logger.h"
 
#include <cstddef>   // for std::size_t
#include <cstdlib>   // for std::malloc / std::free
#include <mutex>     // for std::mutex
#include <new>       // for placement new
#include <semaphore> // for std::counting_semaphore
#include <utility>   // for std::move

namespace ProducerConsumerQueue
{
    template<typename T, std::size_t QueueSize = 10>
    class BlockingQueue
    {
    private:
        std::size_t m_size;
        std::size_t m_pushIndex;
        std::size_t m_popIndex;

        std::counting_semaphore<QueueSize> m_emptySlots;
        std::counting_semaphore<QueueSize> m_fullSlots;

        T* m_data;
        mutable std::mutex m_mutex;

    public:
        // default c'tor
        BlockingQueue() :
            m_size{},
            m_pushIndex{},
            m_popIndex{},
            m_emptySlots{ QueueSize },
            m_fullSlots{ 0 },
            m_data{ static_cast<T*>(std::malloc(sizeof(T) * QueueSize)) }
        {
            static_assert(QueueSize > 0);  // QueueSize == 0 gives malloc(0) and a semaphore that never releases
            Logger::log(std::cout, "Using Blocking Queue with Semaphores");
        }

        // don't need other constructors or assignment operators
        BlockingQueue(const BlockingQueue&) = delete;
        BlockingQueue(BlockingQueue&&) = delete;

        BlockingQueue& operator= (const BlockingQueue&) = delete;
        BlockingQueue& operator= (BlockingQueue&&) = delete;

        // destructor
        ~BlockingQueue()
        {
            while (0 != m_size)
            {
                m_data[m_popIndex].~T();

                ++m_popIndex;
                m_popIndex = m_popIndex % QueueSize;

                --m_size;
            }

            std::free(m_data);
        }

        // public interface
        void push(const T& item)
        {
            m_emptySlots.acquire();
            {
                std::lock_guard<std::mutex> guard{ m_mutex };

                new (m_data + m_pushIndex) T(item);

                ++m_pushIndex;
                m_pushIndex = m_pushIndex % QueueSize;

                ++m_size;

                Logger::log(std::cout, "    Size: ", m_size);
            }
            m_fullSlots.release();
        }

        void push(T&& item)
        {
            m_emptySlots.acquire();
            {
                std::lock_guard<std::mutex> guard{ m_mutex };

                new (m_data + m_pushIndex) T{ std::move(item) };

                ++m_pushIndex;
                m_pushIndex = m_pushIndex % QueueSize;

                ++m_size;

                Logger::log(std::cout, "    Size: ", m_size);
            }
            m_fullSlots.release();
        }

        void pop(T& item)
        {
            m_fullSlots.acquire();
            {
                std::lock_guard<std::mutex> guard{ m_mutex };

                item = std::move(m_data[m_popIndex]);
                m_data[m_popIndex].~T();

                ++m_popIndex;
                m_popIndex = m_popIndex % QueueSize;

                --m_size;

                Logger::log(std::cout, "    Size: ", m_size);
            }
            m_emptySlots.release();
        }

        bool empty() const
        {
            // returned value can be stale the moment the lock is released
            std::lock_guard<std::mutex> guard{ m_mutex };
            return m_size == 0;
        }

        std::size_t size() const
        {
            // returned value can be stale the moment the lock is released
            std::lock_guard<std::mutex> guard{ m_mutex };
            return m_size;
        }
    };
}
// ===========================================================================
// End-of-File
// ===========================================================================
