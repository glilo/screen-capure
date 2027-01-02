#pragma once
#include <QThread>
#include <QDebug>
#include "capture/capturer.h"
#include "common/thread_safe_queue.h"
#include "common/video_frame.h"
#include "common/capture_state.h"
#include <atomic>
#include <functional>
#include <memory>

// Pide frames a un capturador y los mete en la cola. Si falla, reintenta y avisa.
// No sabe de donde viene la imagen.
class CaptureThread : public QThread {
    Q_OBJECT

public:
    // Se llama desde este hilo, no desde el principal
    using StatusCallback = std::function<void(const CaptureStatus& status)>;

private:
    std::unique_ptr<Capturer> capturer; // solo lo usa este hilo
    std::atomic<bool> capturing;
    ThreadSafeQueue<VideoFrame>* queue;
    StatusCallback onStatus;

    CaptureStatus status{ CaptureState::Connecting };   // solo lo usa este hilo

    void setState(CaptureState state, CaptureError error = CaptureError::None);


public:
    explicit CaptureThread(std::unique_ptr<Capturer> capturer, ThreadSafeQueue<VideoFrame>* queue,
        StatusCallback onStatus, QObject* parent = nullptr);
    void stopCapture();
    void run() override;

};