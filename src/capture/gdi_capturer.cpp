#include "capture/gdi_capturer.h"
#include "capture/packet_ptr.h"
#include <QDebug>
#include <cstdlib>
#include <windows.h>
extern "C" {
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libavdevice/avdevice.h>
}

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

GdiCapturer::GdiCapturer(const std::string& videoSize, const std::string& offsetX,
    const std::string& offsetY, int fps)
    : videoSize(videoSize), offsetX(offsetX), offsetY(offsetY), fps(fps) {
}

GdiCapturer::~GdiCapturer() {
    close();
}

bool GdiCapturer::open() {
    close();                     // por si seguia abierto
    avdevice_register_all();     // se puede llamar varias veces sin problema

    const AVInputFormat* inputFormat = av_find_input_format("gdigrab");
    if (!inputFormat) {
        qDebug() << "No se encontro el formato de entrada gdigrab.";
        return false;
    }

    AVDictionary* options = nullptr;
    av_dict_set(&options, "framerate", std::to_string(fps).c_str(), 0);
    av_dict_set(&options, "video_size", videoSize.c_str(), 0);
    av_dict_set(&options, "offset_x", offsetX.c_str(), 0);
    av_dict_set(&options, "offset_y", offsetY.c_str(), 0);
    int ret = avformat_open_input(&formatContext, "desktop", inputFormat, &options);
    av_dict_free(&options);      // libera las opciones que no se hayan usado
    if (ret < 0) {
        char errbuf[AV_ERROR_MAX_STRING_SIZE];
        av_strerror(ret, errbuf, sizeof(errbuf));
        qDebug() << "No se pudo abrir la captura de pantalla: " << errbuf;
        return false;
    }
    return true;
}

bool GdiCapturer::readFrame(VideoFrame& frame) {
    PacketPtr packet(av_packet_alloc());
    if (av_read_frame(formatContext, packet.get()) < 0) return false;
    frame = frameFromBmp(std::move(packet));
    return true;
}

void GdiCapturer::close() {
    avformat_close_input(&formatContext);    // no hace nada si ya estaba cerrado
}
