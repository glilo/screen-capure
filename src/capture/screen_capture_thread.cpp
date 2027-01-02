#include "capture/screen_capture_thread.h"
#include <chrono>
#include <format>

using Clock = std::chrono::steady_clock;

// Tiempo sin imagen a partir del cual se considera un error
static constexpr std::chrono::seconds ERROR_AFTER(3);

// Hora local actual, por ejemplo "12:36:14"
static std::string currentTimeText() {
    const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    return std::format("{:%H:%M:%S}", std::chrono::current_zone()->to_local(now));
}


ScreenCaptureThread::ScreenCaptureThread(const std::string videoSize,
    const std::string offset_x, const std::string offset_y, ThreadSafeQueue<PacketPtr>* queue, int fps,
    CaptureStateCallback onState, QObject* parent)
    : videoSize(videoSize), offset_x(offset_x), offset_y(offset_y), QThread(parent), queue(queue), fps(fps), onState(std::move(onState)), capturing(true) {}

bool ScreenCaptureThread::openCapture() {
    const AVInputFormat* inputFormat = av_find_input_format("gdigrab"); // Usar GDIgrab en Windows
    if (!inputFormat) {
        qDebug() << "No se encontró el formato de entrada gdigrab.";
        return false;
    }

    AVDictionary* options = nullptr;
    av_dict_set(&options, "framerate", std::to_string(fps).c_str(), 0);
    av_dict_set(&options, "video_size", videoSize.c_str(), 0);
    av_dict_set(&options, "offset_x", offset_x.c_str(), 0);
    av_dict_set(&options, "offset_y", offset_y.c_str(), 0);
    av_dict_set(&options, "show_region", "1", 0);
    std::string screenNames = "desktop";
    int ret = avformat_open_input(&formatContext, screenNames.c_str(), inputFormat, &options);
    av_dict_free(&options); // libera las opciones que no se hayan usado
    if (ret < 0) {
        char errbuf[AV_ERROR_MAX_STRING_SIZE];
        av_strerror(ret, errbuf, sizeof(errbuf));
        qDebug() << "No se pudo abrir la captura de pantalla: " << errbuf;
        return false;
    }
    return true;
}

// Avisa solo cuando el estado cambia, no en cada frame
void ScreenCaptureThread::setState(CaptureState newState, const std::string& message) {
    if (newState == state) return;
    state = newState;
    if (onState) onState(newState, message);
}

void ScreenCaptureThread::run() {
    avdevice_register_all(); // Registrar dispositivos

    auto lastFrame = Clock::now();       // cuando llego el ultimo frame
    std::string lostAt;                  // hora del corte (vacia si nunca hubo imagen)

    while (capturing) {                  // bucle de fuera: (re)conectar
        if (openCapture()) {
            while (capturing) {          // bucle de dentro: capturar
                PacketPtr packet(av_packet_alloc());
                if (av_read_frame(formatContext, packet.get()) < 0) {
                    qDebug() << "Error capturando frame, se reintentara.";
                    break;               // sale solo del bucle de dentro
                }
                queue->push(std::move(packet));
                lastFrame = Clock::now();
                setState(CaptureState::Streaming, "");
            }
            avformat_close_input(&formatContext);
        }
        if (!capturing) break;

        // Si llega aqui es que no hay imagen: corte breve o error
        if (state == CaptureState::Streaming) lostAt = currentTimeText();
        if (Clock::now() - lastFrame < ERROR_AFTER) {
            setState(CaptureState::Connecting, "Reconectando...");
        }
        else if (!lostAt.empty()) {
            setState(CaptureState::Error, "Sin captura desde las " + lostAt
                + ". El receptor ve la ultima imagen");
        }
        else {
            setState(CaptureState::Error, "No llega imagen de la pantalla. Reintentando...");
        }
        msleep(500);                     // espera antes de reintentar
    }
}

void ScreenCaptureThread::stopCapture() {
    capturing = false;
}