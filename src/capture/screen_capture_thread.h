#include <QThread>
#include <QDebug>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
#include <libavdevice/avdevice.h>
}
#include "common/thread_safe_queue.h"
#include "common/packet_ptr.h"
#include "common/capture_state.h"
#include <atomic>


class ScreenCaptureThread : public QThread {
    Q_OBJECT

private:
    std::string videoSize;
    std::string offset_x;
    std::string offset_y;
    std::atomic<bool> capturing;
    AVFormatContext* formatContext = nullptr;
    ThreadSafeQueue<PacketPtr>* queue;
    int fps;
    CaptureStateCallback onState;

    CaptureState state = CaptureState::Connecting;   // solo lo usa este hilo

    bool openCapture();
    void setState(CaptureState newState, const std::string& message);


public:
    explicit ScreenCaptureThread(const std::string videoSize,
        const std::string offset_x, const std::string offset_y, 
        ThreadSafeQueue<PacketPtr>* queue, int fps,
        CaptureStateCallback onState, QObject* parent = nullptr);
    void stopCapture();
    void run() override;

};