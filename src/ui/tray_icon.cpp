#include "ui/tray_icon.h"
#include <QPainter>
#include <QPixmap>
#include <QStringList>
#include <algorithm>
#include "ui/state_look.h"

static const char* APP_ICON = ":/share_screen/resource/img/image.ico";
static constexpr int MAX_TOOLTIP = 127;   // limite de Windows

// El icono de la app con una bolita grande en la esquina
static QIcon appIconWithState(CaptureState state) {
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(QRect(0, 0, 64, 64), QIcon(APP_ICON).pixmap(64, 64));
    painter.setPen(QPen(Qt::white, 4));   // borde, para que destaque sobre el icono
    drawStateDot(painter, QRect(28, 28, 33, 33), state);
    painter.end();
    return QIcon(pixmap);
}

// Una linea por fuente; si no cabe, cuantas hay en cada estado
static QString tooltipText(const QStringList& names, const std::vector<CaptureState>& states) {
    QStringList lines;
    for (size_t i = 0; i < states.size(); i++) {
        const StateLook look = lookOf(states[i]);
        lines << look.dot + " " + names[static_cast<int>(i)] + ": " + look.text;
    }
    const QString detail = lines.join("\n");
    if (detail.size() <= MAX_TOOLTIP) return detail;

    QStringList summary;
    for (CaptureState state : { CaptureState::Error, CaptureState::Connecting,
                                CaptureState::Streaming, CaptureState::Stopped }) {
        const auto count = std::count(states.begin(), states.end(), state);
        if (count == 0) continue;
        const StateLook look = lookOf(state);
        summary << look.dot + " " + QString::number(count) + " " + look.text;
    }
    return summary.join("\n");
}

TrayIcon::TrayIcon(QMenu* menu) {
    if (QIcon(APP_ICON).isNull()) qWarning("No se pudo cargar el icono de la bandeja.");

    setIcon(appIconWithState(CaptureState::Stopped));
    setContextMenu(menu);
    show();
}

void TrayIcon::updateStatus(const ScreenController& controller) {
    QStringList names;
    std::vector<CaptureState> states;
    for (const auto& screen : controller.getScreens()) {
        names << QString::fromStdString(screen.getName());
        states.push_back(controller.getStatus(screen.getId()).state);
    }
    setIcon(appIconWithState(controller.getOverallState()));
    setToolTip(tooltipText(names, states));
}
