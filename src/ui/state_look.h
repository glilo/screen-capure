#pragma once
#include <QColor>
#include <QIcon>
#include <QPainter>
#include <QString>
#include "common/capture_state.h"
#include "common/tally.h"

// Como se muestran el estado y el tally al usuario: colores, marcas y textos.
// El rojo es solo para "en el aire"; el error es un triangulo amarillo.

struct StateLook {
    QColor color;
    QString mark;   // emoji, para sitios que solo admiten texto
    QString text;
};

StateLook lookOf(CaptureState state);

// Bolita de color, o triangulo si hay error. El borde es el lapiz que traiga el painter
void drawStateMark(QPainter& painter, const QRect& area, CaptureState state);
QIcon sourceIcon(CaptureState state, Tally tally);   // sobre fondo rojo si esta en el aire

// Explicacion para el usuario; vacia si no hay nada que contar
QString statusMessage(const CaptureStatus& status);
QString tallyText(Tally tally);      // vacio si no hay tally
