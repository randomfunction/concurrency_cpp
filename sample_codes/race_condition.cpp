#include <iostream>
#include <thread>
using namespace std;

int total_orders_processed = 0;

void process_batch() {
    for (int i = 0; i < 100000; ++i) {
        // RACE CONDITION HERE
        total_orders_processed++; 
    }
}

int main() {
    thread t1(process_batch);
    thread t2(process_batch);

    t1.join();
    t2.join();

    cout << "Expected orders processed: 200000\n";
    cout << "Actual orders processed  : " << total_orders_processed << "\n";
    
    return 0;
}