#include <vector>
#include <cfloat>
#include "logger.hpp"
#include "key_mouse.hpp"
#include "app_window.hpp"

void mouse_wheel(AppWindow& appWin, SDL_Event& e) {
	// направление и величина прокрутки
	// обычно y > 0 = вверх, y < 0 = вниз
	appWin.p_rt_renderer->stopRender();
	appWin.getActiveCamera()->decFovY(e.wheel.y * FOV_SPET);
	appWin.p_rt_renderer->startRender(appWin.p_world->threads_N);
}
