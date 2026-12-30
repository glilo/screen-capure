#ifndef THREAD_SAFE_QUEUE_H  // Revisa si el nombre del archivo es apropiado
#define THREAD_SAFE_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>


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

    bool pop(T& item) {
        std::unique_lock<std::mutex> lock(mutex);
        cv.wait(lock, [this] { return !queue.empty() || closed; });
        if (closed) return false;

        item = std::move(queue.front());
        queue.pop();
        return true;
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