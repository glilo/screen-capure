#pragma once
#include <functional>
#include <string>

// Estado de la emision de una fuente de video
enum class CaptureState {
    Stopped,      // gris: no emite
    Connecting,   // naranja: esperando imagen (al arrancar o tras un corte breve)
    Streaming,    // verde: llegan frames
    Error         // rojo: demasiado tiempo sin imagen, o NDI no funciona
};

// Funciones de aviso. Los hilos las llaman desde su propio hilo, no desde el principal
using CaptureStateCallback = std::function<void(CaptureState state, const std::string& message)>;
using SenderFailedCallback = std::function<void(const std::string& message)>;
