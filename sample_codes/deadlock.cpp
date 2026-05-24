#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;

mutex mtx_portfolio_A;
mutex mtx_portfolio_B;

void transfer_A_to_B() {
    lock_guard<mutex> lock1(mtx_portfolio_A);
    cout << "Transfer A->B: Locked Portfolio A.\n";
    
    // Simulating slight processing delay to ensure Thread 2 runs
    this_thread::sleep_for(chrono::milliseconds(10));
    
    cout << "Transfer A->B: Waiting for Portfolio B...\n";
    lock_guard<mutex> lock2(mtx_portfolio_B); // DEADLOCK HERE
    
    cout << "Transfer A->B: Completed.\n";
}

void transfer_B_to_A() {
    lock_guard<mutex> lock1(mtx_portfolio_B);
    cout << "Transfer B->A: Locked Portfolio B.\n";
    
    this_thread::sleep_for(chrono::milliseconds(10));
    
    cout << "Transfer B->A: Waiting for Portfolio A...\n";
    lock_guard<mutex> lock2(mtx_portfolio_A); // DEADLOCK HERE
    
    cout << "Transfer B->A: Completed.\n";
}

int main() {
    cout << "Main: Starting transfers...\n";
    
    thread t1(transfer_A_to_B);
    thread t2(transfer_B_to_A);

    t1.join();
    t2.join();

    cout << "Main: Finished.\n"; // This will never print
    return 0;
}