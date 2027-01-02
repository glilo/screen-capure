#pragma once
#include <string>
#include "capture/capturer.h"

struct AVFormatContext;    // de FFmpeg: solo lo conoce el .cpp

// Captura una zona del escritorio de Windows con GDI (gdigrab de FFmpeg).
class GdiCapturer : public Capturer {
private:
    std::string videoSize;
    std::string offsetX;
    std::string offsetY;
    int fps;
    AVFormatContext* formatContext = nullptr;

public:
    GdiCapturer(const std::string& videoSize, const std::string& offsetX,
        const std::string& offsetY, int fps);
    ~GdiCapturer() override;
    GdiCapturer(const GdiCapturer&) = delete;
    GdiCapturer& operator=(const GdiCapturer&) = delete;

    bool open() override;
    bool readFrame(VideoFrame& frame) override;
    void close() override;
};
