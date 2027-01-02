#ifndef SCREEN_H
#define SCREEN_H

#include <string>
#include <memory>
#include "capture/screen_capture_thread.h"
#include "common/thread_safe_queue.h"
#include "common/video_frame.h"
#include "ndi/NDISenderThread.h"




class Screen {
private:
    int id;                     // Identificador único de la pantalla
    std::string name;           // Modelo y display de la pantalla 
    std::string resolution;     // Resolución de la pantalla
    std::string nameId;         // display de la pantalla
    std::string xPos;           // posición x de la pantalla
    std::string yPos;           // posición y de la pantalla
    std::unique_ptr<ThreadSafeQueue<VideoFrame>> queue;
    std::unique_ptr<ScreenCaptureThread> captureThread;
    std::unique_ptr<NDISenderThread> senderThread;
    int fps = 25;






public:
    bool isCapturing = false;
    // Constructor
    Screen(int id, const std::string& name, const std::string& resolution, const std::string& nameId, const std::string& xPos, const std::string& yPos);
    ~Screen();
    Screen(Screen&&) noexcept = default;

    // Getters
    int getId() const;
    const std::string& getName() const;
    const std::string& getResolution() const;
    const std::string& getNameId() const;
    const std::string& getxPos() const;
    const std::string& getyPos() const;

    //Setters
    void setName(const std::string& newName);

    // Los avisos llegan desde los hilos de captura y envio, no desde el principal
    void startCapture(ScreenCaptureThread::StatusCallback onCaptureStatus,
        NDISenderThread::FailedCallback onSenderFailed,
        NDISenderThread::TallyCallback onTally);
    void stopCapture();

};

#endif // SCREEN_H

