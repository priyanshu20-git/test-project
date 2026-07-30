// 1. Includes
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <string>
#include "ringbuffer.hpp"
#include "Safequeue.hpp"

// 2. Constants
const size_t OPERATIONS = 1'000'000;
const size_t QUEUE_SIZE = 1024;

// 3. producer<QueueType> template function
template<typename QueueType>
void producer(QueueType& queue){
    for(int i = 1; i <= OPERATIONS; i++){
        while(!queue.push(i)){
            // handles CPU
            #if defined(__x86_64__) || defined(_M_X64)
            __builtin_ia32_pause();
            #elif defined(__aarch64__)
            asm volatile("yield" ::: "memory");
            #endif
        }
    }
}

// 4. consumer<QueueType> template function
template<typename QueueType>
void consumer(QueueType& queue){
    int item = 0;
    for(int i = 1; i <= OPERATIONS; i++){
        while(!queue.pop(item)){
            // handles CPU
            #if defined(__x86_64__) || defined(_M_X64)
            __builtin_ia32_pause();
            #elif defined(__aarch64__)
            asm volatile("yield" ::: "memory");
            #endif
        }
    }
    std::cout << "[" << "Consumer] Finished verifying. Last item processed: " << item << std::endl;
}

// 5. runBenchmark template function
template<typename QueueType>
double runBenchmark(const std::string& name, QueueType& queue) {
    std::cout << "\n--- Running Benchmark: " << name << " ---\n";
    
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // Create threads using lambdas capturing the queue by reference
    std::thread producerThread([&queue]() { producer(queue); });
    std::thread consumerThread([&queue]() { consumer(queue); });
    
    producerThread.join();
    consumerThread.join();
    
    auto end_time = std::chrono::high_resolution_clock::now();
    double duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    
    std::cout << "Benchmark Completed in: " << duration << " ms\n";
    
    // Guard against 0ms durations in fast runs
    if (duration > 0) {
        double ops_per_sec = (static_cast<double>(OPERATIONS) / duration) * 1000.0;
        std::cout << "Throughput: " << ops_per_sec << " operations/sec\n";
    } else {
        std::cout << "Throughput: Incalculable (duration near 0ms)\n";
    }
    
    return duration;
}

// 6. main()
int main(){
    std::cout << "Starting SPSC Queue Benchmark (" << OPERATIONS << " items)\n";
    std::cout << "===========================================\n";

    // Benchmark 1 — Lock-Free
    SPSCQueue<int, QUEUE_SIZE> lockFreeQueue;
    double lockFreeDuration = runBenchmark("Lock-Free SPSC", lockFreeQueue);

    // Benchmark 2 — Mutex
    SafeQueueAdapter<int> mutexQueue; 
    double mutexDuration = runBenchmark("Mutex SafeQueue", mutexQueue);

    // Print speedup comparison
    std::cout << "\n===========================================\n";
    std::cout << "Performance Comparison:\n";
    if (lockFreeDuration > 0 && mutexDuration > 0) {
        double speedup = mutexDuration / lockFreeDuration;
        std::cout << "Lock-Free SPSC is " << speedup << "x faster than Mutex SafeQueue\n";
    } else {
        std::cout << "Execution time too short to reliably compute precise speedup.\n";
    }
    
    return 0;
}