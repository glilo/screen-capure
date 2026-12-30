#include "NDISenderThread.h"
#include <QDebug>
#include <cstdlib>
#include <windows.h>
#include <Processing.NDI.Lib.h>

NDISenderThread::NDISenderThread(const std::string& sourceName, ThreadSafeQueue<PacketPtr>* queue)
    : sourceName(sourceName), queue(queue) {
}

void NDISenderThread::run()
{
    // 1. Crear el emisor: el nombre que verán los demás
    NDIlib_send_create_t config(sourceName.c_str(), nullptr, false, false);
    NDIlib_send_instance_t sender = NDIlib_send_create(&config);
    if (!sender) {
        qDebug() << "No se pudo crear el emisor NDI.";
        return;
    }

    PacketPtr packet;
    while (queue->pop(packet)) {
        // 2. Leer las cabeceras del BMP
        auto* file = reinterpret_cast<BITMAPFILEHEADER*>(packet->data);
        auto* info = reinterpret_cast<BITMAPINFOHEADER*>(packet->data + sizeof(BITMAPFILEHEADER));

        // 3. Describir el frame
        NDIlib_video_frame_v2_t frame;
        frame.xres = info->biWidth;
        frame.yres = std::abs(info->biHeight);
        frame.FourCC = NDIlib_FourCC_video_type_BGRX;
        frame.frame_rate_N = 25;
        frame.frame_rate_D = 1;
        frame.line_stride_in_bytes = info->biWidth * 4;    // bytes por fila
        frame.p_data = packet->data + file->bfOffBits;     // salta la cabecera

        // 4. Enviar
        NDIlib_send_send_video_v2(sender, &frame);
    }

    NDIlib_send_destroy(sender);
}
