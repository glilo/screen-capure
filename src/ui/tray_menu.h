#ifndef TRAY_MENU_H
#define TRAY_MENU_H

#include <QSystemTrayIcon>
#include <QMenu>
#include <vector>
#include "screen/Screen.h"
#include "screen/screen_controller.h"

class TrayMenu : public QMenu {
    Q_OBJECT // Esta macro es esencial para señales, slots y el sistema de meta-objetos de Qt

public:
    explicit TrayMenu(QWidget* parent = nullptr);
    void buildMenu(ScreenController* screenController);
    void initializeTrayIcon();

private:
    // Partes del menu de cada fuente que cambian con su estado
    struct SourceEntry {
        QMenu* menu;
        QAction* messageAction;
        QAction* startStopAction;
    };

    QSystemTrayIcon trayIcon;
    ScreenController* controller = nullptr;   // solo lo usa, no es su dueno
    std::vector<SourceEntry> sources;         // mismo orden que las pantallas

    void updateSource(int screenId);
    void createQuitAction();
    void createRefreshAction(ScreenController* screenController);
    void refreshMenu(ScreenController* screenController);
};

#endif // TRAY_MENU_H
