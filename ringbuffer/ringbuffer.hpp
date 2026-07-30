#pragma once 

#include <atomic>
#include <array>
#include <cstddef>
#include <utility>

template<typename T, size_t N>
class SPSCQueue{
   
    static_assert((N&(N-1))==0, "Queue size should be a power of 2");
    // this checks whether the size of queue is a power of 2 or not if not 
    // thenm it gives the messsege

    private:
      std:: array<T,N> m_buffer;

      alignas(64) std::atomic<size_t> m_head{0};
      char m_padding[64- sizeof(std::atomic<size_t>)];
      alignas(64) std::atomic<size_t> m_tail{0};


    public:

    SPSCQueue()=default;

    bool push( T item){
        size_t current_tail=m_tail.load(std::memory_order_relaxed);
        size_t next_tail=(current_tail+1)&(N-1);
        size_t current_head=m_head.load(std::memory_order_relaxed);


        // CHECKING WHETHER QUEUE IS FULL
        if(next_tail==current_head)return false;

        m_buffer[current_tail]=std::move(item);

        m_tail.store(next_tail, std::memory_order_release);
        return true;
        
    }

    bool pop(T &item){

        size_t current_head=m_head.load(std::memory_order_relaxed);
        size_t current_tail=m_tail.load(std::memory_order_acquire);

        if(current_tail==current_head)return false;

        item=std::move(m_buffer[current_head]);
        size_t next_head =(current_head+1)&(N-1);

        m_head.store(next_head, std::memory_order_release);
        return true;

    }
};