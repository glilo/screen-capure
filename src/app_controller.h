#ifndef APP_CONTROLLER_H
#define APP_CONTROLLER_H

#include <memory>
#include "tray_menu.h"
#include "screen_controller.h"


class AppController {
public:
    AppController();
    void run();

private:
    std::unique_ptr <ScreenController> screenController;
    std::unique_ptr<TrayMenu>  trayMenu;

};

#endif // APP_CONTROLLER_H