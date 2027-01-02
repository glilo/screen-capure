#include "app_controller.h"
#include <QApplication>
#include <QMetaObject>

AppController::AppController() {
    // Unico punto que une el controlador con Qt: como ejecutar algo en el hilo principal
    screenController = std::make_unique<ScreenController>([](std::function<void()> task) {
        QMetaObject::invokeMethod(qApp, std::move(task), Qt::QueuedConnection);
    });
    trayMenu = std::make_unique<TrayMenu>(screenController.get(), [this]() { refreshScreens(); });
    trayIcon = std::make_unique<TrayIcon>(trayMenu.get());

    screenController->setOnStatusChanged([this](int screenId) {
        trayMenu->updateSource(screenId);
        trayIcon->updateStatus(*screenController);
    });
}

void AppController::run() {
    refreshScreens();
}

// Detectar pantallas y construir el menú
void AppController::refreshScreens() {
    screenController->stopAllCaptures();
    screenController->detectScreens();
    trayMenu->buildMenu();
    trayIcon->updateStatus(*screenController);
}
