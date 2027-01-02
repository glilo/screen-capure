#ifndef TRAY_MENU_H
#define TRAY_MENU_H

#include <QMenu>
#include <functional>
#include <vector>
#include "screen/screen_controller.h"
#include "ui/source_menu.h"

// Menu principal: un submenu por fuente, Refresh y Exit
class TrayMenu : public QMenu {
    Q_OBJECT // Esta macro es esencial para señales, slots y el sistema de meta-objetos de Qt

public:
    TrayMenu(ScreenController* controller, std::function<void()> onRefresh, QWidget* parent = nullptr);

    void buildMenu();                  // lo rehace con las pantallas que haya ahora
    void updateSource(int screenId);   // su submenu, y Refresh si cambia el tally

private:
    ScreenController* controller;      // solo lo usa
    std::function<void()> onRefresh;
    std::vector<SourceMenu*> sources;  // mismo orden que las pantallas; su dueno es este menu (Qt)
    QAction* refreshAction = nullptr;

    void clearMenu();
    void createQuitAction();
    void createRefreshAction();
    void updateRefreshAction();
};

#endif // TRAY_MENU_H
