#include "ui/state_look.h"
#include <QDateTime>
#include <QPixmap>
#include <QPolygonF>

static const QColor ON_AIR_COLOR(200, 32, 42);   // el mismo rojo que tray_on_air.svg

StateLook lookOf(CaptureState state) {
    switch (state) {
    case CaptureState::Streaming:  return { QColor(40, 170, 70), QStringLiteral("\U0001F7E2"), "emitiendo" };
    case CaptureState::Connecting: return { QColor(245, 150, 0), QStringLiteral("\U0001F7E0"), "conectando" };
    case CaptureState::Error:      return { QColor(250, 200, 0), QStringLiteral("\u26A0\uFE0F"), "con error" };
    default:                       return { QColor(150, 150, 150), QStringLiteral("\u26AA"), "sin emitir" };
    }
}

static void drawWarning(QPainter& painter, const QRectF& area) {
    const QPointF top(area.center().x(), area.top());
    painter.drawPolygon(QPolygonF({ top, area.bottomRight(), area.bottomLeft() }));

    // La exclamacion: un palo y un punto
    const double unit = area.width() / 10;
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(40, 40, 40));
    painter.drawRect(QRectF(top.x() - unit / 2, area.top() + unit * 3.6, unit, unit * 3));
    painter.drawRect(QRectF(top.x() - unit / 2, area.top() + unit * 7.4, unit, unit));
}

void drawStateMark(QPainter& painter, const QRect& area, CaptureState state) {
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(lookOf(state).color);
    if (state == CaptureState::Error) drawWarning(painter, area);
    else painter.drawEllipse(area);
    painter.restore();
}

QIcon sourceIcon(CaptureState state, Tally tally) {
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    if (tally == Tally::Program) {
        painter.setBrush(ON_AIR_COLOR);
        painter.drawRoundedRect(QRect(0, 0, 64, 64), 12, 12);
        painter.setPen(QPen(Qt::white, 4));   // borde, para que la marca destaque sobre el rojo
        drawStateMark(painter, QRect(14, 14, 36, 36), state);
    }
    else {
        drawStateMark(painter, QRect(8, 8, 48, 48), state);
    }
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

QString tallyText(Tally tally) {
    switch (tally) {
    case Tally::Program: return "EN EL AIRE";
    case Tally::Preview: return "En previo";
    default:             return QString();
    }
}
