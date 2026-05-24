#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

mutex mtx_portfolio_A;
mutex mtx_portfolio_B;

void transfer_A_to_B() {
    // scoped_lock acquires both mutexes safely.
    scoped_lock lock(mtx_portfolio_A, mtx_portfolio_B);
    
    cout << "Transfer A->B: Locked both portfolios securely.\n";
    this_thread::sleep_for(chrono::milliseconds(10));
    cout << "Transfer A->B: Completed.\n";
    
    // Both mutexes are released when lock goes out of scope.
}

void transfer_B_to_A() {
    // Even though we pass B then A, scoped_lock handles the underlying 
    // lock acquisition order to guarantee no deadlocks with other scoped_locks.
    scoped_lock lock(mtx_portfolio_B, mtx_portfolio_A);
    
    cout << "Transfer B->A: Locked both portfolios securely.\n";
    this_thread::sleep_for(chrono::milliseconds(10));
    cout << "Transfer B->A: Completed.\n";
}

int main() {
    cout << "Main: Starting transfers...\n";
    
    thread t1(transfer_A_to_B);
    thread t2(transfer_B_to_A);

    t1.join();
    t2.join();

    cout << "Main: Finished perfectly.\n";
    return 0;
}