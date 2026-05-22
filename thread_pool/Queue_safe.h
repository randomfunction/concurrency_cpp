#pragma once

#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <stdexcept>

template <typename T>
class QueueSafe {
private:
    std::queue<T> q;
    std::mutex m;
    std::condition_variable cv;
    bool closed = false;

public:
    void push(T value) {
        std::unique_lock<std::mutex> lock(m);
        if (closed) {
            throw std::runtime_error("cannot push to a closed queue");
        }

        q.push(std::move(value));
        cv.notify_one();
    }

    bool wait_pop(T& value) {
        std::unique_lock<std::mutex> lock(m);
        cv.wait(lock, [this] { return closed || !q.empty(); });

        if (q.empty()) {
            return false;
        }

        value = std::move(q.front());
        q.pop();
        return true;
    }

    void close() {
        std::unique_lock<std::mutex> lock(m);
        closed = true;
        cv.notify_all();
    }

    bool empty() {
        std::unique_lock<std::mutex> lock(m);
        return q.empty();
    }
};
