#include "ui/tray_menu.h"
#include <QAction>
#include <QApplication>
#include <QDebug>
#include <QPainter>
#include <QPixmap>
#include <QSystemTrayIcon>


// Dibuja la bolita de color que corresponde a cada estado
static QIcon stateIcon(CaptureState state) {
    QColor color;
    switch (state) {
    case CaptureState::Stopped:    color = QColor(150, 150, 150); break;
    case CaptureState::Connecting: color = QColor(245, 150, 0);   break;
    case CaptureState::Streaming:  color = QColor(40, 170, 70);   break;
    case CaptureState::Error:      color = QColor(215, 40, 40);   break;
    }

    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawEllipse(8, 8, 48, 48);
    painter.end();
    return QIcon(pixmap);
}

TrayMenu::TrayMenu(QWidget* parent) : QMenu(parent), trayIcon(nullptr) {
    initializeTrayIcon(); // Configuramos el ícono de la bandeja al crear la instancia
}

void TrayMenu::initializeTrayIcon() {
    // Establecer el ícono
    QIcon icon(":/share_screen/resource/img/image.ico");
    trayIcon.setIcon(icon);

    // Verificar si el ícono se cargó correctamente
    if (icon.isNull()) {
        qWarning("No se pudo cargar el icono de la bandeja.");
        return;
    }

    // Asignar el menú al tray icon
    trayIcon.setContextMenu(this);

    // Mostrar el tray icon
    trayIcon.show();
}

void TrayMenu::buildMenu(ScreenController* screenController) {
    controller = screenController;
    controller->setOnStatusChanged([this](int screenId) { updateSource(screenId); });

    // Crear menús dinámicamente para las pantallas detectadas
    for (auto &screen : screenController->getScreens()) {
        QMenu* screenSubMenu = new QMenu(QString::fromStdString(screen.getName()), this);

        // Añadir resolución
        QAction* resolutionAction = new QAction(
            QString::fromStdString("Resolution: " + screen.getResolution()), screenSubMenu);
        resolutionAction->setEnabled(false);
        screenSubMenu->addAction(resolutionAction);

        // Mensaje de estado: solo se ve si hay algo que decir
        QAction* messageAction = screenSubMenu->addAction("");
        messageAction->setEnabled(false);

        int idScreen = screen.getId();
        QAction* startStopAction = screenSubMenu->addAction("Start");
        connect(startStopAction, &QAction::triggered, this, [&screen, screenController]() {
            qDebug() << screen.getNameId();
            if (screen.isCapturing) {
                screenController->stopScreenCapture(screen.getId());
            }
            else {
                screenController->startScreenCapture(screen.getId());
            }
            });


        // Añadir acción de prueba
       
        addMenu(screenSubMenu); // Añadir el submenú al menú principal
        sources.push_back({ screenSubMenu, messageAction, startStopAction });
        updateSource(idScreen);
    }
    createRefreshAction(screenController);
    createQuitAction();
}

// Pone la bolita, el mensaje y el texto Start/Stop segun el estado de la fuente
void TrayMenu::updateSource(int screenId) {
    if (screenId < 0 || screenId >= static_cast<int>(sources.size())) return;

    const ScreenStatus status = controller->getStatus(screenId);
    const SourceEntry& source = sources[screenId];
    source.menu->setIcon(stateIcon(status.state));
    source.messageAction->setText(QString::fromStdString(status.message));
    source.messageAction->setVisible(!status.message.empty());
    source.startStopAction->setText(status.state == CaptureState::Stopped ? "Start" : "Stop");
}

void TrayMenu::createQuitAction() {
    // Añadir la acción de salir
    QAction* quitAction = new QAction("Exit", this);
    connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);
    addAction(quitAction);
}

void TrayMenu::createRefreshAction(ScreenController* screenController) {
    QAction* refreshAction = new QAction("Refresh", this);
    connect(refreshAction, &QAction::triggered, this, [this, screenController]() {
        this->refreshMenu(screenController);  // Pasando el parámetro a refreshMenu
        });
    addAction(refreshAction);

}

void TrayMenu::refreshMenu(ScreenController* screenController) {
    for (auto& source : sources) source.menu->deleteLater();
    sources.clear();
    this->clear();  // Limpiar el menú antes de actualizar
    screenController->stopAllCaptures(); // Detener todas las capturas activas
    screenController->detectScreens();   // Redetectar pantallas
    buildMenu(screenController);

}