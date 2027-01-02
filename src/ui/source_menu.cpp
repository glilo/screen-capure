#include "ui/source_menu.h"
#include "ui/state_look.h"

SourceMenu::SourceMenu(const Screen& screen, ScreenController* controller, QWidget* parent)
    : QMenu(QString::fromStdString(screen.getName()), parent), screenId(screen.getId()), controller(controller)
{
    QAction* resolutionAction = addAction(QString::fromStdString("Resolution: " + screen.getResolution()));
    resolutionAction->setEnabled(false);

    messageAction = addAction("");
    messageAction->setEnabled(false);

    startStopAction = addAction("");
    connect(startStopAction, &QAction::triggered, this, [this]() { toggleCapture(); });

    updateStatus();
}

void SourceMenu::updateStatus() {
    const CaptureStatus status = controller->getStatus(screenId);
    const QString message = statusMessage(status);

    setIcon(stateIcon(status.state));
    messageAction->setText(message);
    messageAction->setVisible(!message.isEmpty());
    startStopAction->setText(status.state == CaptureState::Stopped ? "Start" : "Stop");
}

void SourceMenu::toggleCapture() {
    if (controller->getStatus(screenId).state == CaptureState::Stopped) {
        controller->startScreenCapture(screenId);
    }
    else {
        controller->stopScreenCapture(screenId);
    }
}
