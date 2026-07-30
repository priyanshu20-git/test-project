# pragma once
// can be used istead of ifdef and define

# include<queue>
#include<mutex>
#include<condition_variable>

template<typename T>
// Template is used so that the function can automatically understand the datatype

class SafeQueue{
    private:
    std::queue<T> m_queue;
    mutable std::mutex m_mutex;
    std:: condition_variable m_cv; // helps in consumer blocking

    public:
    SafeQueue()=default;
    // initialised constructor as default

    void push(T item){

        std::lock_guard<std::mutex>lock(m_mutex);
        // lock as soon as a thread acess it

        m_queue.push(std::move(item));
        //move helps in teansferring thhe ownership of the data

        m_cv.notify_one();
        // notifies a single thread in waitlist
    }


    T pop(){

        std::unique_lock<std::mutex>lock(m_mutex);
        // here we used unique_lock because here we will apply condition

        m_cv.wait(lock, [this]() { return !m_queue.empty();});
        // this will return true when it is safe to proceed
        // here [this] is used to pass the reference to the safe queue class
        //so the the wait can access the m_queue


        T item = std::move(m_queue.front());

        m_queue.pop();

        return item;  
    }

    bool isEmpty() const{
      std::lock_guard<std::mutex>lock(m_mutex);
      return m_queue.empty();
    }

};



template<typename T>
class SafeQueueAdapter {
private:
    SafeQueue<T> m_queue;  

public:
    bool push(T item) {
        // one line — call m_queue.push, return true
        return (m_queue.push(std::move(item)), true);
    }

    bool pop(T& item) {
        // one line — call m_queue.pop, assign to item, return true
        return (item = m_queue.pop(), true);
    }
};