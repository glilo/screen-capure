#pragma once
#include <memory>
#include <string>
#include "capture/capturer.h"

// Elige con que tecnologia se captura, segun el sistema operativo.
// Solo crea el capturador: los frames no pasan por aqui.
class CaptureManager {
public:
    static std::unique_ptr<Capturer> createScreenCapturer(const std::string& videoSize,
        const std::string& offsetX, const std::string& offsetY, int fps);
};
