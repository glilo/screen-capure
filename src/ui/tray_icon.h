#pragma once
#include <QSystemTrayIcon>
#include "screen/screen_controller.h"

// Icono de la bandeja: resume el estado de todas las fuentes
class TrayIcon : public QSystemTrayIcon {
public:
    explicit TrayIcon(QMenu* menu);

    void updateStatus(const ScreenController& controller);
};
