#pragma once
#include <condition_variable>
#include <utility>
#include <mutex>
#include <queue>

template <typename Type>
class blockingQueue {
public:
    bool push(Type value) {
        {
            std::lock_guard lock(mtx_);
            if (stopped_) {
                return false;
            }
            queue_.push(std::move(value));
        }
        cv_.notify_one();
        return true;
    }

    bool pop(Type &out) {
        std::unique_lock lock(mtx_);
        cv_.wait(lock, [this] { return stopped_ || !queue_.empty(); });

        if (queue_.empty()) {
            return false;
        }

        out = std::move(queue_.front());
        queue_.pop();
        return true;
    }
    void stop() {
        {
            std::lock_guard lock(mtx_);
            stopped_ = true;
        }
        cv_.notify_all();
    }

private:
    std::mutex mtx_;
    std::condition_variable cv_;
    std::queue<Type> queue_;
    bool stopped_ = false;
};