#pragma once
#include <QThread>
#include <string>
#include <functional>
#include "common/thread_safe_queue.h"
#include "common/tally.h"
#include "common/video_frame.h"

class NDISenderThread : public QThread {
public:
    // Se llaman desde este hilo, no desde el principal
    using FailedCallback = std::function<void()>;
    using TallyCallback = std::function<void(Tally)>;   // solo cuando cambia

private:
    std::string sourceName;
    ThreadSafeQueue<VideoFrame>* queue;
    int fps;
    FailedCallback onFailed;
    TallyCallback onTally;

public:
    NDISenderThread(const std::string& sourceName, ThreadSafeQueue<VideoFrame>* queue, int fps,
        FailedCallback onFailed, TallyCallback onTally);
    void run() override;
};