#include "capture/capture_manager.h"
#ifdef _WIN32
#include "capture/gdi_capturer.h"
#endif

std::unique_ptr<Capturer> CaptureManager::createScreenCapturer(const std::string& videoSize,
    const std::string& offsetX, const std::string& offsetY, int fps) {
#ifdef _WIN32
    return std::make_unique<GdiCapturer>(videoSize, offsetX, offsetY, fps);
#else
#error "Captura de pantalla no implementada para este sistema operativo."
#endif
}
