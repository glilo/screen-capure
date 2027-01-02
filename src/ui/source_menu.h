#pragma once
#include <QAction>
#include <QMenu>
#include "screen/screen_controller.h"

// Submenu de una fuente de video: su marca, su tally, su mensaje y el boton Start/Stop
class SourceMenu : public QMenu {
public:
    SourceMenu(const Screen& screen, ScreenController* controller, QWidget* parent);

    void updateStatus();   // vuelve a pintar segun lo que diga el controlador

private:
    int screenId;
    ScreenController* controller;   // solo lo usa
    QAction* tallyAction;
    QAction* messageAction;
    QAction* startStopAction;

    void toggleCapture();
};
