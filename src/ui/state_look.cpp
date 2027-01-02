#include "ui/state_look.h"
#include <QDateTime>
#include <QPixmap>

StateLook lookOf(CaptureState state) {
    switch (state) {
    case CaptureState::Streaming:  return { QColor(40, 170, 70), QStringLiteral("\U0001F7E2"), "emitiendo" };
    case CaptureState::Connecting: return { QColor(245, 150, 0), QStringLiteral("\U0001F7E0"), "conectando" };
    case CaptureState::Error:      return { QColor(215, 40, 40), QStringLiteral("\U0001F534"), "con error" };
    default:                       return { QColor(150, 150, 150), QStringLiteral("\u26AA"), "sin emitir" };
    }
}

void drawStateDot(QPainter& painter, const QRect& area, CaptureState state) {
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(lookOf(state).color);
    painter.drawEllipse(area);
}

QIcon stateIcon(CaptureState state) {
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setPen(Qt::NoPen);
    drawStateDot(painter, QRect(8, 8, 48, 48), state);
    painter.end();
    return QIcon(pixmap);
}

static QString errorMessage(const CaptureStatus& status) {
    if (status.error == CaptureError::NdiSender) return "No se pudo crear el emisor NDI";
    if (!status.lostAt) return "No llega imagen de la pantalla. Reintentando...";

    const auto seconds = std::chrono::system_clock::to_time_t(*status.lostAt);
    return "Sin captura desde las " + QDateTime::fromSecsSinceEpoch(seconds).toString("HH:mm:ss")
        + ". El receptor ve la ultima imagen";
}

QString statusMessage(const CaptureStatus& status) {
    switch (status.state) {
    case CaptureState::Connecting: return status.lostAt ? "Reconectando..." : "Conectando...";
    case CaptureState::Error:      return errorMessage(status);
    default:                       return QString();
    }
}
