#pragma once
#include <QThread>
#include <string>
#include "./thread_safe_queue.h"
#include "./packet_ptr.h"

class NDISenderThread : public QThread {
private:
    std::string sourceName;
    ThreadSafeQueue<PacketPtr>* queue;
    int fps;

public:
    NDISenderThread(const std::string& sourceName, ThreadSafeQueue<PacketPtr>* queue, int fps);
    void run() override;
};