#include "capture/screen_capture_thread.h"
#include "common/packet_ptr.h"
#include <chrono>
#include <cstdlib>
#include <windows.h>

using Clock = std::chrono::steady_clock;

// Tiempo sin imagen a partir del cual se considera un error
static constexpr std::chrono::seconds ERROR_AFTER(3);

// gdigrab entrega cada imagen como un archivo BMP: cabeceras y despues los pixeles.
// No copia la imagen: el frame se queda con la memoria del paquete.
static VideoFrame frameFromBmp(PacketPtr packet) {
    auto* file = reinterpret_cast<const BITMAPFILEHEADER*>(packet->data);
    auto* info = reinterpret_cast<const BITMAPINFOHEADER*>(packet->data + sizeof(BITMAPFILEHEADER));

    VideoFrame frame;
    frame.width = info->biWidth;
    frame.height = std::abs(info->biHeight);           // en negativo: primera fila arriba
    frame.stride = info->biWidth * 4;
    frame.pixels = packet->data + file->bfOffBits;     // salta las cabeceras
    frame.memory = std::move(packet);
    return frame;
}


ScreenCaptureThread::ScreenCaptureThread(const std::string videoSize,
    const std::string offset_x, const std::string offset_y, ThreadSafeQueue<VideoFrame>* queue, int fps,
    StatusCallback onStatus, QObject* parent)
    : videoSize(videoSize), offset_x(offset_x), offset_y(offset_y), QThread(parent), queue(queue), fps(fps), onStatus(std::move(onStatus)), capturing(true) {}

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
void ScreenCaptureThread::setState(CaptureState state, CaptureError error) {
    if (state == status.state) return;
    status.state = state;
    status.error = error;
    if (onStatus) onStatus(status);
}

void ScreenCaptureThread::run() {
    avdevice_register_all(); // Registrar dispositivos

    auto lastFrame = Clock::now();       // cuando llego el ultimo frame

    while (capturing) {                  // bucle de fuera: (re)conectar
        if (openCapture()) {
            while (capturing) {          // bucle de dentro: capturar
                PacketPtr packet(av_packet_alloc());
                if (av_read_frame(formatContext, packet.get()) < 0) {
                    qDebug() << "Error capturando frame, se reintentara.";
                    break;               // sale solo del bucle de dentro
                }
                queue->push(frameFromBmp(std::move(packet)));
                lastFrame = Clock::now();
                setState(CaptureState::Streaming);
            }
            avformat_close_input(&formatContext);
        }
        if (!capturing) break;

        // Si llega aqui es que no hay imagen: corte breve o error
        if (status.state == CaptureState::Streaming) status.lostAt = std::chrono::system_clock::now();
        if (Clock::now() - lastFrame < ERROR_AFTER) setState(CaptureState::Connecting);
        else setState(CaptureState::Error, CaptureError::NoImage);
        msleep(500);                     // espera antes de reintentar
    }
}

void ScreenCaptureThread::stopCapture() {
    capturing = false;
}