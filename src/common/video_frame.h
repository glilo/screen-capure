#pragma once
#include <cstdint>
#include <memory>

// Una imagen lista para usar, venga de donde venga.
// Formato de los pixeles: BGRX, 4 bytes por pixel, primera fila arriba.
struct VideoFrame {
    int width = 0;
    int height = 0;
    int stride = 0;                     // bytes por fila
    const uint8_t* pixels = nullptr;    // apunta dentro de memory
    std::shared_ptr<void> memory;       // mantiene vivos los pixeles y los libera al final

    bool isEmpty() const { return pixels == nullptr; }
};
