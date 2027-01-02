#include "capture/capture_thread.h"
#include <chrono>

using Clock = std::chrono::steady_clock;

// Tiempo sin imagen a partir del cual se considera un error
static constexpr std::chrono::seconds ERROR_AFTER(3);


CaptureThread::CaptureThread(std::unique_ptr<Capturer> capturer, ThreadSafeQueue<VideoFrame>* queue,
    StatusCallback onStatus, QObject* parent)
    : QThread(parent), capturer(std::move(capturer)), queue(queue), onStatus(std::move(onStatus)), capturing(true) {}

// Avisa solo cuando el estado cambia, no en cada frame
void CaptureThread::setState(CaptureState state, CaptureError error) {
    if (state == status.state) return;
    status.state = state;
    status.error = error;
    if (onStatus) onStatus(status);
}

void CaptureThread::run() {
    auto lastFrame = Clock::now();       // cuando llego el ultimo frame

    while (capturing) {                  // bucle de fuera: (re)conectar
        if (capturer->open()) {
            while (capturing) {          // bucle de dentro: capturar
                VideoFrame frame;
                if (!capturer->readFrame(frame)) {
                    qDebug() << "Error capturando frame, se reintentara.";
                    break;               // sale solo del bucle de dentro
                }
                queue->push(std::move(frame));
                lastFrame = Clock::now();
                setState(CaptureState::Streaming);
            }
            capturer->close();
        }
        if (!capturing) break;

        // Si llega aqui es que no hay imagen: corte breve o error
        if (status.state == CaptureState::Streaming) status.lostAt = std::chrono::system_clock::now();
        if (Clock::now() - lastFrame < ERROR_AFTER) setState(CaptureState::Connecting);
        else setState(CaptureState::Error, CaptureError::NoImage);
        msleep(500);                     // espera antes de reintentar
    }
}

void CaptureThread::stopCapture() {
    capturing = false;
}