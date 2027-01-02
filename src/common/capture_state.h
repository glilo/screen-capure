#pragma once
#include <chrono>
#include <optional>

// Estado de la emision de una fuente de video, de menos a mas grave.
// El orden importa: el estado general es el mayor de todos.
enum class CaptureState {
    Stopped,      // no emite
    Streaming,    // llegan frames
    Connecting,   // esperando imagen (al arrancar o tras un corte breve)
    Error         // ver CaptureError
};

enum class CaptureError {
    None,
    NoImage,      // demasiado tiempo sin imagen; se sigue reintentando
    NdiSender     // hay captura, pero no se pudo crear el emisor NDI
};

// Los hechos, sin textos: como contarselo al usuario lo decide la interfaz
struct CaptureStatus {
    CaptureState state = CaptureState::Stopped;
    CaptureError error = CaptureError::None;
    std::optional<std::chrono::system_clock::time_point> lostAt;   // ultimo corte; vacio si aun no hubo
};
