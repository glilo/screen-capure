#ifndef THREAD_SAFE_QUEUE_H  // Revisa si el nombre del archivo es apropiado
#define THREAD_SAFE_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

enum class PopResult { Frame, Timeout, Closed };

template<typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;
    std::mutex mutex;
    std::condition_variable cv;
    size_t maxSize;
    bool closed = false;

public:
    explicit ThreadSafeQueue(size_t maxSize = 2) : maxSize(maxSize) {}

    void push(T item) {
        std::lock_guard<std::mutex> lock(mutex);
        if (closed) return;
        if (queue.size() >= maxSize) {
            queue.pop();
        }
        queue.push(std::move(item));
        cv.notify_one();
    }

    PopResult popFor(T& item, std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mutex);
        bool ready = cv.wait_for(lock, timeout, [this] { return !queue.empty() || closed; });
        if (closed) return PopResult::Closed;
        if (!ready) return PopResult::Timeout;    // item conserva el frame anterior

        item = std::move(queue.front());
        queue.pop();
        return PopResult::Frame;
    }

    void close() {
        std::lock_guard<std::mutex> lock(mutex);
        closed = true;
        cv.notify_all();
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.empty();
    }
};

#endif // THREAD_SAFE_QUEUE_H