#pragma once
#include <QColor>
#include <QIcon>
#include <QPainter>
#include <QString>
#include "common/capture_state.h"

// Como se muestra cada estado al usuario: colores, bolitas y textos

struct StateLook {
    QColor color;
    QString dot;    // emoji, para sitios que solo admiten texto
    QString text;
};

StateLook lookOf(CaptureState state);

void drawStateDot(QPainter& painter, const QRect& area, CaptureState state);
QIcon stateIcon(CaptureState state);

// Explicacion para el usuario; vacia si no hay nada que contar
QString statusMessage(const CaptureStatus& status);
