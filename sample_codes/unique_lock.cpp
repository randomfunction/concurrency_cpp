#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

mutex system_mutex;
int shared_resource = 0;

void optimized_worker(int worker_id) {
    // 1. Create the lock, but explicitly tell it NOT to lock the mutex yet.
    unique_lock<mutex> lock(system_mutex, defer_lock);

    // Simulate heavy local computation or formatting. 
    // This doesn't touch shared_resource, so we don't need the lock.
    // If we used lock_guard at the top of the function, we'd be blocking 
    // other threads needlessly during this step.
    cout << "Worker " << worker_id << " doing local computation...\n";
    this_thread::sleep_for(chrono::milliseconds(50));

    // 2. We are ready to touch the shared data. Acquire the lock now.
    lock.lock();
    
    shared_resource++;
    cout << "Worker " << worker_id << " updated resource to: " << shared_resource << "\n";
    
    // 3. Unlock early. The shared data is updated, so let other threads at it.
    lock.unlock();

    // Do post-processing or cleanup. Again, no lock needed here.
    cout << "Worker " << worker_id << " doing post-processing...\n";
}

int main() {
    thread t1(optimized_worker, 1);
    thread t2(optimized_worker, 2);

    t1.join();
    t2.join();

    return 0;
}

/*
A unique_lock has to maintain an internal boolean flag to track whether it currently owns the mutex or not (so its destructor knows whether to call unlock()). This makes it slightly heavier and marginally slower than lock_guard, which has zero overhead.
*/