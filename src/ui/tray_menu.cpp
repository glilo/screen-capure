#include "ui/tray_menu.h"
#include <QAction>
#include <QApplication>

TrayMenu::TrayMenu(ScreenController* controller, std::function<void()> onRefresh, QWidget* parent)
    : QMenu(parent), controller(controller), onRefresh(std::move(onRefresh)) {
}

void TrayMenu::buildMenu() {
    clearMenu();

    // Crear menús dinámicamente para las pantallas detectadas
    for (const auto& screen : controller->getScreens()) {
        auto* source = new SourceMenu(screen, controller, this);
        addMenu(source);
        sources.push_back(source);
    }
    createRefreshAction();
    createQuitAction();
}

void TrayMenu::updateSource(int screenId) {
    if (screenId < 0 || screenId >= static_cast<int>(sources.size())) return;
    sources[screenId]->updateStatus();
    updateRefreshAction();
}

void TrayMenu::clearMenu() {
    for (auto* source : sources) source->deleteLater();
    sources.clear();
    clear();
    refreshAction = nullptr;   // lo ha borrado clear()
}

void TrayMenu::createQuitAction() {
    // Añadir la acción de salir
    QAction* quitAction = new QAction("Exit", this);
    connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);
    addAction(quitAction);
}

void TrayMenu::createRefreshAction() {
    refreshAction = new QAction(this);
    connect(refreshAction, &QAction::triggered, this, [this]() { onRefresh(); });
    addAction(refreshAction);
    updateRefreshAction();
}

// Refresh para todas las capturas: se bloquea mientras haya alguna en el aire
void TrayMenu::updateRefreshAction() {
    const bool onAir = controller->getOverallTally() == Tally::Program;
    refreshAction->setEnabled(!onAir);
    refreshAction->setText(onAir ? "Refresh (hay una fuente en el aire)" : "Refresh");
}
