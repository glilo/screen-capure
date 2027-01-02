#include "screen/Screen.h"
#include "capture/capture_manager.h"
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif

// Constructor
Screen::Screen(int id, const std::string& name, const std::string& resolution, const std::string& nameId, const std::string& xPos, const std::string& yPos)
    : id(id), name(name), resolution(resolution), nameId(nameId), xPos(xPos), yPos(yPos) {
}

Screen::~Screen()
{
    stopCapture();
}


// Getters
int Screen::getId() const {
    return id;
}

const std::string& Screen::getName() const {
    return name;
}

const std::string& Screen::getResolution() const {
    return resolution;
}

const std::string& Screen::getNameId() const
{
    return nameId;
}

const std::string& Screen::getxPos() const
{
    return xPos;
}

const std::string& Screen::getyPos() const
{
    return yPos;
}

void Screen::setName(const std::string& newName)
{
    name = newName;
}

void Screen::startCapture(CaptureThread::StatusCallback onCaptureStatus,
    NDISenderThread::FailedCallback onSenderFailed,
    NDISenderThread::TallyCallback onTally)
{
    if (isCapturing) return;
    queue = std::make_unique<ThreadSafeQueue<VideoFrame>>();
    senderThread = std::make_unique<NDISenderThread>(name, queue.get(), fps, std::move(onSenderFailed),
        std::move(onTally));
    captureThread = std::make_unique<CaptureThread>(
        CaptureManager::createScreenCapturer(resolution, xPos, yPos, fps),
        queue.get(), std::move(onCaptureStatus));
    captureThread->start();
    senderThread->start();
    isCapturing = true;
}

void Screen::stopCapture()
{
    if (captureThread) {
        captureThread->stopCapture();  // 1. le pide que pare
        captureThread->wait();         // 2. espera a que termine
        captureThread.reset();         // 3. borra el hilo
    }
    if (senderThread) {
        queue->close();
        senderThread->wait();         // 2. espera a que termine
        senderThread.reset();         // 3. borra el hilo
    }
    queue.reset();                     // 4. borra la cola
    isCapturing = false;
}

