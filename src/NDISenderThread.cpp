#include "NDISenderThread.h"

NDISenderThread::NDISenderThread(ThreadSafeQueue* queue, QObject* parent):
	QThread(parent), running(true){}

void NDISenderThread::stopProcessing()
{
	running = false;
}

void NDISenderThread::run()
{
    while (running) {
        AVPacket packet;
        if (queue->pop(packet)) {
            qDebug() << "Frame recibido en el consumidor y enviado por NDI.";
            // Procesar y enviar el frame usando NDI
            av_packet_unref(&packet);
        }
    }
}

