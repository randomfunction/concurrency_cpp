#pragma once

#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <stdexcept>
using namespace std;

template <typename T>
class QueueSafe {
private:
    queue<T> q;
    mutex m;
    condition_variable cv;
    bool closed = false;

public:
    void push(T value) {
        unique_lock<mutex> lock(m);
        if (closed) {
            throw runtime_error("cannot push to a closed queue");
        }

        q.push(move(value));
        cv.notify_one();
    }

    bool wait_pop(T& value) {
        unique_lock<mutex> lock(m);
        cv.wait(lock, [this] { return closed || !q.empty(); });

        if (q.empty()) {
            return false;
        }

        value = move(q.front());
        q.pop();
        return true;
    }

    void close() {
        unique_lock<mutex> lock(m);
        closed = true;
        cv.notify_all();
    }

    bool empty() {
        unique_lock<mutex> lock(m);
        return q.empty();
    }
};
