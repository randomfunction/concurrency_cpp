#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>

using namespace std;

mutex mtx;
condition_variable cv;
queue<int> order_queue;
bool system_running = true;

// The Consumer: Matching Engine
void process_orders() {
    while (true) {
        unique_lock<mutex> lock(mtx);
        
        // Wait releases the lock and puts the thread to sleep until notified.
        // The lambda function protects against "spurious wakeups".
        cv.wait(lock, []{ return !order_queue.empty() || !system_running; });

        // If we wake up, the queue is empty, and the system is shutting down, exit.
        if (order_queue.empty() && !system_running) {
            cout << "Consumer: Shutting down.\n";
            break;
        }

        // We hold the lock and the queue has data. Safe to read and pop.
        int order_id = order_queue.front();
        order_queue.pop();
        
        // Unlock before doing the heavy work to keep the critical section small.
        lock.unlock();
        
        cout << "Consumer: Executed order " << order_id << "\n";
    }
}

// The Producer: Order Gateway
void receive_orders() {
    for (int i = 1; i <= 3; ++i) {
        this_thread::sleep_for(chrono::milliseconds(100)); // Simulate network I/O
        
        // Scope the lock_guard to just the push operation
        {
            lock_guard<mutex> lock(mtx);
            order_queue.push(i);
            cout << "Producer: Received order " << i << "\n";
        }
        
        // Notify one waiting thread that data is available.
        cv.notify_one(); 
    }

    // Shut down the system
    {
        lock_guard<mutex> lock(mtx);
        system_running = false;
    }
    
    // Wake up the consumer so it can see the shutdown flag and exit cleanly.
    cv.notify_all(); 
}

int main() {
    thread consumer(process_orders);
    thread producer(receive_orders);

    producer.join();
    consumer.join();

    return 0;
}