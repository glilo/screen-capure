#include <QThread>
#include <QDebug>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
#include <libavdevice/avdevice.h>
}
#include "./thread_safe_queue.h"

class NDISenderThread : public QThread {
    Q_OBJECT

private:
    bool running;
    AVFormatContext* formatContext = nullptr;
    ThreadSafeQueue* queue;


public:
    explicit NDISenderThread(ThreadSafeQueue* queue, QObject* parent = nullptr);
    void stopProcessing();
    void run() override;

};
