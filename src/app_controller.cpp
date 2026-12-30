#include "app_controller.h"

AppController::AppController() {
    trayMenu = std::make_unique <TrayMenu>();
    screenController = std::make_unique <ScreenController>();
}

void AppController::run() {
    // Detectar pantallas y construir el menú
    screenController->detectScreens();
    trayMenu->buildMenu(screenController.get());
}