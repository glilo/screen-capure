#include "ndi/NDISenderThread.h"
#include <QDebug>
#include <Processing.NDI.Lib.h>

NDISenderThread::NDISenderThread(const std::string& sourceName, ThreadSafeQueue<VideoFrame>* queue, int fps,
    FailedCallback onFailed, TallyCallback onTally)
    : sourceName(sourceName), queue(queue), fps(fps), onFailed(std::move(onFailed)),
    onTally(std::move(onTally)) {
}

// Lo que dice el receptor ahora mismo, sin esperar
static Tally readTally(NDIlib_send_instance_t sender) {
    NDIlib_tally_t tally;
    NDIlib_send_get_tally(sender, &tally, 0);
    if (tally.on_program) return Tally::Program;
    if (tally.on_preview) return Tally::Preview;
    return Tally::None;
}

void NDISenderThread::run()
{
    // 1. Crear el emisor: el nombre que verán los demás
    NDIlib_send_create_t config(sourceName.c_str(), nullptr, false, false);
    NDIlib_send_instance_t sender = NDIlib_send_create(&config);
    if (!sender) {
        qDebug() << "No se pudo crear el emisor NDI.";
        if (onFailed) onFailed();
        return;
    }

    const std::chrono::milliseconds maxWait(1500 / fps);    // frame y medio
    VideoFrame image;    // guarda siempre el ultimo frame valido
    Tally lastTally = Tally::None;
    while (true) {
        PopResult result = queue->popFor(image, maxWait);
        if (result == PopResult::Closed) break;

        const Tally tally = readTally(sender);
        if (tally != lastTally) {
            lastTally = tally;
            if (onTally) onTally(tally);
        }

        if (image.isEmpty()) continue;    // aun no ha llegado ninguno
        if (result == PopResult::Timeout) qDebug() << "Repito el ultimo frame.";

        // 2. Describir el frame para NDI
        NDIlib_video_frame_v2_t frame;
        frame.xres = image.width;
        frame.yres = image.height;
        frame.FourCC = NDIlib_FourCC_video_type_BGRX;
        frame.frame_rate_N = fps;
        frame.frame_rate_D = 1;
        frame.line_stride_in_bytes = image.stride;
        frame.p_data = const_cast<uint8_t*>(image.pixels);    // NDI lo pide sin const, pero solo lee

        // 3. Enviar
        NDIlib_send_send_video_v2(sender, &frame);
    }

    NDIlib_send_destroy(sender);
}
