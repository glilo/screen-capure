#include "ui/source_menu.h"
#include "ui/state_look.h"

SourceMenu::SourceMenu(const Screen& screen, ScreenController* controller, QWidget* parent)
    : QMenu(QString::fromStdString(screen.getName()), parent), screenId(screen.getId()), controller(controller)
{
    QAction* resolutionAction = addAction(QString::fromStdString("Resolution: " + screen.getResolution()));
    resolutionAction->setEnabled(false);

    tallyAction = addAction("");
    tallyAction->setEnabled(false);

    messageAction = addAction("");
    messageAction->setEnabled(false);

    startStopAction = addAction("");
    connect(startStopAction, &QAction::triggered, this, [this]() { toggleCapture(); });

    updateStatus();
}

static void showIfAny(QAction* action, const QString& text) {
    action->setText(text);
    action->setVisible(!text.isEmpty());
}

static QString startStopText(CaptureState state, Tally tally) {
    if (state == CaptureState::Stopped) return "Start";
    return tally == Tally::Program ? QStringLiteral("Stop (est\u00E1 en el aire)") : "Stop";
}

void SourceMenu::updateStatus() {
    const CaptureStatus status = controller->getStatus(screenId);
    const Tally tally = controller->getTally(screenId);

    setIcon(sourceIcon(status.state, tally));
    showIfAny(tallyAction, tallyText(tally));
    showIfAny(messageAction, statusMessage(status));
    startStopAction->setText(startStopText(status.state, tally));
}

void SourceMenu::toggleCapture() {
    if (controller->getStatus(screenId).state == CaptureState::Stopped) {
        controller->startScreenCapture(screenId);
    }
    else {
        controller->stopScreenCapture(screenId);
    }
}
