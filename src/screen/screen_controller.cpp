#include "screen/screen_controller.h"
#include <algorithm>

ScreenController::ScreenController(MainThreadRunner runInMainThread)
	: runInMainThread(std::move(runInMainThread))
{
}

void ScreenController::setOnStatusChanged(StatusChangedCallback callback)
{
	onStatusChanged = std::move(callback);
}

void ScreenController::detectScreens()
{
	screens = ScreenManager::detectScreens();
	tracking.assign(screens.size(), Tracking());
}

void ScreenController::startScreenCapture(int screenId)
{
	if (!isValid(screenId) || screens[screenId].isCapturing) return;

	// Cada Start lleva un numero para descartar avisos atrasados de uno anterior
	const int session = ++lastSession;
	tracking[screenId] = { CaptureStatus{ CaptureState::Connecting }, Tally::None, session };

	// Estas funciones se ejecutan en los hilos: solo pasan el aviso al principal
	screens[screenId].startCapture(
		[this, screenId, session](const CaptureStatus& status) {
			runInMainThread([this, screenId, session, status]() { updateStatus(screenId, session, status); });
		},
		[this, screenId, session]() {
			const CaptureStatus failed{ CaptureState::Error, CaptureError::NdiSender };
			runInMainThread([this, screenId, session, failed]() { updateStatus(screenId, session, failed); });
		},
		[this, screenId, session](Tally tally) {
			runInMainThread([this, screenId, session, tally]() { updateTally(screenId, session, tally); });
		});
	notifyStatusChanged(screenId);
}

void ScreenController::stopScreenCapture(int screenId)
{
	if (!isValid(screenId)) return;

	screens[screenId].stopCapture();
	tracking[screenId] = Tracking();
	notifyStatusChanged(screenId);
}

void ScreenController::stopAllCaptures() {
	for (int id = 0; id < static_cast<int>(screens.size()); id++) {
		if (screens[id].isCapturing) {
			stopScreenCapture(id);  // Detiene cada captura activa
		}
	}
	screens.clear(); // Limpia el vector de pantallas
	tracking.clear();
}

const std::vector<Screen>& ScreenController::getScreens() const
{
	return screens;
}

CaptureStatus ScreenController::getStatus(int screenId) const
{
	return isValid(screenId) ? tracking[screenId].status : CaptureStatus();
}

CaptureState ScreenController::getOverallState() const
{
	CaptureState overall = CaptureState::Stopped;
	for (const auto& entry : tracking) overall = std::max(overall, entry.status.state);
	return overall;
}

Tally ScreenController::getTally(int screenId) const
{
	return isValid(screenId) ? tracking[screenId].tally : Tally::None;
}

Tally ScreenController::getOverallTally() const
{
	Tally overall = Tally::None;
	for (const auto& entry : tracking) overall = std::max(overall, entry.tally);
	return overall;
}

bool ScreenController::isValid(int screenId) const
{
	return screenId >= 0 && screenId < static_cast<int>(screens.size());
}

bool ScreenController::isCurrent(int screenId, int session) const
{
	return isValid(screenId) && tracking[screenId].session == session;
}

void ScreenController::updateStatus(int screenId, int session, const CaptureStatus& status)
{
	if (!isCurrent(screenId, session)) return;

	// Si NDI fallo no se envia nada: que siga llegando captura no lo arregla
	CaptureStatus& current = tracking[screenId].status;
	if (current.error == CaptureError::NdiSender) return;

	current = status;
	notifyStatusChanged(screenId);
}

void ScreenController::updateTally(int screenId, int session, Tally tally)
{
	if (!isCurrent(screenId, session)) return;

	tracking[screenId].tally = tally;
	notifyStatusChanged(screenId);
}

void ScreenController::notifyStatusChanged(int screenId)
{
	if (onStatusChanged) onStatusChanged(screenId);
}
