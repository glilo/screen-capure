#include "screen/screen_controller.h"

ScreenController::ScreenController(MainThreadRunner runInMainThread)
	: runInMainThread(std::move(runInMainThread))
{
}

void ScreenController::setOnStatusChanged(StatusChangedCallback callback)
{
	onStatusChanged = std::move(callback);
}

void ScreenController::notifyStatusChanged(int screenId)
{
	if (onStatusChanged) onStatusChanged(screenId);
}

bool ScreenController::isValid(int screenId) const
{
	return screenId >= 0 && screenId < static_cast<int>(screens.size());
}

void ScreenController::detectScreens()
{
	screens = ScreenManager::detectScreens();
	statuses.assign(screens.size(), ScreenStatus());
}

void ScreenController::startScreenCapture(int screenId)
{
	if (!isValid(screenId) || screens[screenId].isCapturing) return;

	// Cada Start lleva un numero para descartar avisos atrasados de uno anterior
	const int session = ++lastSession;
	statuses[screenId] = { CaptureState::Connecting, "Conectando...", session, false };

	// Estas funciones se ejecutan en los hilos: solo pasan el aviso al principal
	screens[screenId].startCapture(
		[this, screenId, session](CaptureState state, const std::string& message) {
			runInMainThread([this, screenId, session, state, message]() {
				onCaptureState(screenId, session, state, message);
			});
		},
		[this, screenId, session](const std::string& message) {
			runInMainThread([this, screenId, session, message]() {
				onSenderFailed(screenId, session, message);
			});
		});
	notifyStatusChanged(screenId);
}

void ScreenController::stopScreenCapture(int screenId)
{
	if (!isValid(screenId)) return;

	screens[screenId].stopCapture();
	statuses[screenId] = ScreenStatus();
	notifyStatusChanged(screenId);
}

void ScreenController::onCaptureState(int screenId, int session, CaptureState state, const std::string& message)
{
	if (!isValid(screenId) || statuses[screenId].session != session) return;  // aviso atrasado
	if (statuses[screenId].senderFailed) return;  // hay captura, pero no se esta enviando

	statuses[screenId].state = state;
	statuses[screenId].message = message;
	notifyStatusChanged(screenId);
}

void ScreenController::onSenderFailed(int screenId, int session, const std::string& message)
{
	if (!isValid(screenId) || statuses[screenId].session != session) return;  // aviso atrasado

	statuses[screenId].senderFailed = true;
	statuses[screenId].state = CaptureState::Error;
	statuses[screenId].message = message;
	notifyStatusChanged(screenId);
}

ScreenStatus ScreenController::getStatus(int screenId) const
{
	return isValid(screenId) ? statuses[screenId] : ScreenStatus();
}

const std::vector<Screen>& ScreenController::getScreens() const
{
	return screens;
}

void ScreenController::stopAllCaptures() {
	for (int id = 0; id < screens.size();  id++) {
		if (screens[id].isCapturing) {
			stopScreenCapture(id);  // Detiene cada captura activa
		}
	}
	screens.clear(); // Limpia el vector de pantallas
	statuses.clear();
}
