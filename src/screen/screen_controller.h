#pragma once
#include <functional>
#include <string>
#include <vector>
#include "screen/Screen.h"
#include "screen/screen_manager.h"
#include "common/capture_state.h"

// Lo que el menu necesita saber de cada fuente
struct ScreenStatus {
	CaptureState state = CaptureState::Stopped;
	std::string message;
	int session = 0;            // numero de Start; 0 si esta parada
	bool senderFailed = false;  // NDI fallo: no volver a verde aunque haya captura
};

class ScreenController
{
public:
	// Ejecuta una tarea en el hilo principal. Quien crea el controlador decide como
	using MainThreadRunner = std::function<void(std::function<void()>)>;
	using StatusChangedCallback = std::function<void(int screenId)>;

private:
	MainThreadRunner runInMainThread;
	StatusChangedCallback onStatusChanged;
	std::vector<Screen> screens;
	std::vector<ScreenStatus> statuses;   // uno por pantalla, en el mismo orden
	int lastSession = 0;

	bool isValid(int screenId) const;
	void onCaptureState(int screenId, int session, CaptureState state, const std::string& message);
	void onSenderFailed(int screenId, int session, const std::string& message);
	void notifyStatusChanged(int screenId);
public:
	explicit ScreenController(MainThreadRunner runInMainThread);

	// callback se llama siempre en el hilo principal. Solo hay uno: el ultimo sustituye al anterior
	void setOnStatusChanged(StatusChangedCallback callback);

	void detectScreens();
	void startScreenCapture(int screenId);
	void stopScreenCapture(int screenId);
	const std::vector<Screen>& getScreens() const;
	ScreenStatus getStatus(int screenId) const;
	void stopAllCaptures();
};
