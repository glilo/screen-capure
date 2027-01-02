#ifndef APP_CONTROLLER_H
#define APP_CONTROLLER_H

#include <memory>
#include "ui/tray_icon.h"
#include "ui/tray_menu.h"
#include "screen/screen_controller.h"

// Crea las piezas y las conecta entre si
class AppController {
public:
    AppController();
    void run();

private:
    // Lo que se usa va antes que quien lo usa
    std::unique_ptr<ScreenController> screenController;
    std::unique_ptr<TrayMenu> trayMenu;
    std::unique_ptr<TrayIcon> trayIcon;

    void refreshScreens();
};

#endif // APP_CONTROLLER_H
