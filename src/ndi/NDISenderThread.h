#pragma once
#include <QThread>
#include <string>
#include "common/thread_safe_queue.h"
#include "common/packet_ptr.h"
#include "common/capture_state.h"

class NDISenderThread : public QThread {
private:
    std::string sourceName;
    ThreadSafeQueue<PacketPtr>* queue;
    int fps;
    SenderFailedCallback onFailed;

public:
    NDISenderThread(const std::string& sourceName, ThreadSafeQueue<PacketPtr>* queue, int fps,
        SenderFailedCallback onFailed);
    void run() override;
};