#pragma once
#include <functional>
#include <vector>
#include "screen/Screen.h"
#include "screen/screen_manager.h"
#include "common/capture_state.h"
#include "common/tally.h"

class ScreenController
{
public:
	// Ejecuta una tarea en el hilo principal. Quien crea el controlador decide como
	using MainThreadRunner = std::function<void(std::function<void()>)>;
	using StatusChangedCallback = std::function<void(int screenId)>;

	explicit ScreenController(MainThreadRunner runInMainThread);

	// Avisa de cambios de estado o de tally, siempre en el hilo principal. Solo hay uno: el ultimo sustituye al anterior
	void setOnStatusChanged(StatusChangedCallback callback);

	void detectScreens();
	void startScreenCapture(int screenId);
	void stopScreenCapture(int screenId);
	void stopAllCaptures();

	const std::vector<Screen>& getScreens() const;
	CaptureStatus getStatus(int screenId) const;
	CaptureState getOverallState() const;   // el mas grave de todas las pantallas
	Tally getTally(int screenId) const;
	Tally getOverallTally() const;          // el mas importante de todas las pantallas

private:
	struct Tracking {
		CaptureStatus status;
		Tally tally = Tally::None;
		int session = 0;   // numero de Start; 0 si esta parada
	};

	MainThreadRunner runInMainThread;
	StatusChangedCallback onStatusChanged;
	std::vector<Screen> screens;
	std::vector<Tracking> tracking;   // uno por pantalla, en el mismo orden
	int lastSession = 0;

	bool isValid(int screenId) const;
	bool isCurrent(int screenId, int session) const;   // falso si el aviso es de un Start anterior
	void updateStatus(int screenId, int session, const CaptureStatus& status);
	void updateTally(int screenId, int session, Tally tally);
	void notifyStatusChanged(int screenId);
};
