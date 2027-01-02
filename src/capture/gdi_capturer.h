#pragma once
#include <string>
#include "common/video_frame.h"

struct AVFormatContext;    // de FFmpeg: solo lo conoce el .cpp

// Captura una zona del escritorio de Windows con GDI (gdigrab de FFmpeg).
// Entrega los frames ya normalizados. No reintenta: solo dice si ha fallado.
class GdiCapturer {
private:
    std::string videoSize;
    std::string offsetX;
    std::string offsetY;
    int fps;
    AVFormatContext* formatContext = nullptr;

public:
    GdiCapturer(const std::string& videoSize, const std::string& offsetX,
        const std::string& offsetY, int fps);
    ~GdiCapturer();
    GdiCapturer(const GdiCapturer&) = delete;
    GdiCapturer& operator=(const GdiCapturer&) = delete;

    bool open();
    bool readFrame(VideoFrame& frame);    // espera al siguiente frame; false si falla
    void close();
};
