#pragma once
#include "common/video_frame.h"

// Contrato: lo que debe saber hacer cualquier fuente de imagen.
// Quien lo usa no sabe que tecnologia hay detras.
class Capturer {
public:
    virtual ~Capturer() = default;

    virtual bool open() = 0;
    // Espera al siguiente frame y lo entrega normalizado, con el tamano real
    // de la fuente. Devuelve false si falla: reintentar es cosa de quien llama.
    virtual bool readFrame(VideoFrame& frame) = 0;
    virtual void close() = 0;
};
