#pragma once
#include <QThread>
#include <string>
#include "common/thread_safe_queue.h"
#include "common/packet_ptr.h"

class NDISenderThread : public QThread {
private:
    std::string sourceName;
    ThreadSafeQueue<PacketPtr>* queue;
    int fps;

public:
    NDISenderThread(const std::string& sourceName, ThreadSafeQueue<PacketPtr>* queue, int fps);
    void run() override;
};