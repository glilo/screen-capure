#pragma once
#include <QThread>
#include <string>
#include <functional>
#include "common/thread_safe_queue.h"
#include "common/packet_ptr.h"

class NDISenderThread : public QThread {
public:
    // Se llama desde este hilo, no desde el principal
    using FailedCallback = std::function<void()>;

private:
    std::string sourceName;
    ThreadSafeQueue<PacketPtr>* queue;
    int fps;
    FailedCallback onFailed;

public:
    NDISenderThread(const std::string& sourceName, ThreadSafeQueue<PacketPtr>* queue, int fps,
        FailedCallback onFailed);
    void run() override;
};