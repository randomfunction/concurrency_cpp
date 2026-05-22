#include <chrono>
#include <functional>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

#include "Queue_safe.h"

using namespace std;

class ThreadPool {
private:
    vector<thread> workers;
    QueueSafe<function<void()>> tasks;
    mutex state_mutex;
    bool stopped = false;

    void worker_loop() {
        function<void()> task;

        while (tasks.wait_pop(task)) {
            task();
        }
    }

public:
    explicit ThreadPool(size_t num_threads) {
        for (size_t i = 0; i < num_threads; ++i) {
            workers.emplace_back([this] { worker_loop(); });
        }
    }

    ~ThreadPool() {
        shutdown();
    }

    template <typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args)
        -> future<typename invoke_result<F, Args...>::type> {
        using ReturnType = typename invoke_result<F, Args...>::type;

        auto task = make_shared<packaged_task<ReturnType()>>(
            bind(forward<F>(f), forward<Args>(args)...));

        future<ReturnType> result = task->get_future();

        {
            lock_guard<mutex> lock(state_mutex);
            if (stopped) {
                throw runtime_error("thread pool has been stopped");
            }
        }

        tasks.push([task] { (*task)(); });
        return result;
    }

    void shutdown() {
        {
            lock_guard<mutex> lock(state_mutex);
            if (stopped) {
                return;
            }
            stopped = true;
        }

        tasks.close();

        for (thread& worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
    }
};

mutex print_mutex;

int square_number(int value) {
    this_thread::sleep_for(chrono::milliseconds(100));
    {
        lock_guard<mutex> lock(print_mutex);
        cout << "Processing " << value
                  << " on thread " << this_thread::get_id() << '\n';
    }
    return value * value;
}

int main() {
    ThreadPool pool(3);
    vector<future<int>> results;

    for (int i = 1; i <= 5; ++i) {
        results.push_back(pool.enqueue(square_number, i));
    }

    cout << "Results:\n";
    for (future<int>& result : results) {
        cout << result.get() << '\n';
    }

    return 0;
}
