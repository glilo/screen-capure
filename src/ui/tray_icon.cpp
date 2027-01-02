#include "ui/tray_icon.h"
#include <QPainter>
#include <QPixmap>
#include <QStringList>
#include <algorithm>
#include "ui/state_look.h"

static const char* TRAY_ICON = ":/img/tray.ico";
static const char* TRAY_ICON_ON_AIR = ":/img/tray_on_air.ico";
static const QString ON_AIR_MARK = QStringLiteral("\U0001F534");   // bolita roja
static constexpr int MAX_TOOLTIP = 127;   // limite de Windows

struct SourceSummary {
    QString name;
    CaptureState state;
    Tally tally;
};

// El fondo dice el tally (rojo = en el aire) y la marca de la esquina, el estado
static QIcon trayIconWith(CaptureState state, Tally tally) {
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    const QIcon base(tally == Tally::Program ? TRAY_ICON_ON_AIR : TRAY_ICON);
    painter.drawPixmap(QRect(0, 0, 64, 64), base.pixmap(64, 64));
    painter.setPen(QPen(Qt::white, 4));   // borde, para que destaque sobre el icono
    drawStateMark(painter, QRect(28, 28, 33, 33), state);
    painter.end();
    return QIcon(pixmap);
}

static QString tooltipLine(const SourceSummary& source) {
    const StateLook look = lookOf(source.state);
    if (source.tally == Tally::None) return look.mark + " " + source.name + ": " + look.text;

    const QString tally = tallyText(source.tally);
    const QString mark = source.tally == Tally::Program ? ON_AIR_MARK : look.mark;
    return mark + " " + source.name + ": " + tally + ", " + look.text;
}

// Una linea por fuente; si no cabe, cuantas hay en el aire y en cada estado
static QString tooltipText(const std::vector<SourceSummary>& sources) {
    QStringList lines;
    for (const auto& source : sources) lines << tooltipLine(source);
    const QString detail = lines.join("\n");
    if (detail.size() <= MAX_TOOLTIP) return detail;

    QStringList summary;
    const auto onAir = std::count_if(sources.begin(), sources.end(),
        [](const SourceSummary& source) { return source.tally == Tally::Program; });
    if (onAir > 0) summary << ON_AIR_MARK + " " + QString::number(onAir) + " " + tallyText(Tally::Program);

    for (CaptureState state : { CaptureState::Error, CaptureState::Connecting,
                                CaptureState::Streaming, CaptureState::Stopped }) {
        const auto count = std::count_if(sources.begin(), sources.end(),
            [state](const SourceSummary& source) { return source.state == state; });
        if (count == 0) continue;
        const StateLook look = lookOf(state);
        summary << look.mark + " " + QString::number(count) + " " + look.text;
    }
    return summary.join("\n");
}

TrayIcon::TrayIcon(QMenu* menu) {
    if (QIcon(TRAY_ICON).isNull()) qWarning("No se pudo cargar el icono de la bandeja.");

    setIcon(trayIconWith(CaptureState::Stopped, Tally::None));
    setContextMenu(menu);
    show();
}

void TrayIcon::updateStatus(const ScreenController& controller) {
    std::vector<SourceSummary> sources;
    for (const auto& screen : controller.getScreens()) {
        sources.push_back({ QString::fromStdString(screen.getName()),
            controller.getStatus(screen.getId()).state, controller.getTally(screen.getId()) });
    }
    setIcon(trayIconWith(controller.getOverallState(), controller.getOverallTally()));
    setToolTip(tooltipText(sources));
}
