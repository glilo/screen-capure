#include <QThread>
#include <QDebug>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
#include <libavdevice/avdevice.h>
}
#include "common/thread_safe_queue.h"
#include "common/video_frame.h"
#include "common/capture_state.h"
#include <atomic>
#include <functional>


class ScreenCaptureThread : public QThread {
    Q_OBJECT

public:
    // Se llama desde este hilo, no desde el principal
    using StatusCallback = std::function<void(const CaptureStatus& status)>;

private:
    std::string videoSize;
    std::string offset_x;
    std::string offset_y;
    std::atomic<bool> capturing;
    AVFormatContext* formatContext = nullptr;
    ThreadSafeQueue<VideoFrame>* queue;
    int fps;
    StatusCallback onStatus;

    CaptureStatus status{ CaptureState::Connecting };   // solo lo usa este hilo

    bool openCapture();
    void setState(CaptureState state, CaptureError error = CaptureError::None);


public:
    explicit ScreenCaptureThread(const std::string videoSize,
        const std::string offset_x, const std::string offset_y, 
        ThreadSafeQueue<VideoFrame>* queue, int fps,
        StatusCallback onStatus, QObject* parent = nullptr);
    void stopCapture();
    void run() override;

};