#include "app_controller.h"
#include <QApplication>
#include <QMetaObject>

AppController::AppController() {
    trayMenu = std::make_unique <TrayMenu>();
    // Unico punto que une el controlador con Qt: como ejecutar algo en el hilo principal
    screenController = std::make_unique<ScreenController>([](std::function<void()> task) {
        QMetaObject::invokeMethod(qApp, std::move(task), Qt::QueuedConnection);
    });
}

void AppController::run() {
    // Detectar pantallas y construir el menú
    screenController->detectScreens();
    trayMenu->buildMenu(screenController.get());
}