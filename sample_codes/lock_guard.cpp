#include <iostream>
#include <thread>
#include <mutex>

int total_orders_processed = 0;
std::mutex order_mutex; // The shared mutex protecting the shared data

void process_batch() {
    for (int i = 0; i < 100000; ++i) {
        // The lock_guard acquires the mutex here.
        // If another thread already holds it, this thread will block (sleep) and wait.
        std::lock_guard<std::mutex> lock(order_mutex);
        
        // Safe to modify: only one thread can be here at a time.
        total_orders_processed++; 
        
        // The lock_guard goes out of scope at the end of this loop iteration 
        // and automatically releases the mutex.
    }
}

int main() {
    std::thread t1(process_batch);
    std::thread t2(process_batch);

    t1.join();
    t2.join();

    std::cout << "Expected orders processed: 200000\n";
    std::cout << "Actual orders processed  : " << total_orders_processed << "\n";
    
    return 0;
}