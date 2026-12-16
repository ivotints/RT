#include "key_mouse.hpp"
#include "app_window.hpp"
#include "terminal_line.hpp"

// Object
void rigth(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord += appWin.getActiveCamera()->basis.right * STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.k, ANGLE_STEP);
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.j, ANGLE_STEP);
	appWin.getActiveShape()->transform();
	// Logger::log(INFO, "appWin.getActiveShape() -> ", appWin.getActiveShape());
	// Logger::log(INFO, "appWin.getActiveShapeIdx() -> ", appWin.getActiveShapeIdx());
}

void left(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord -= appWin.getActiveCamera()->basis.right * STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.k, -ANGLE_STEP);
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.j, -ANGLE_STEP);
	appWin.getActiveShape()->transform();
}

void up(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->basis.coord += appWin.getActiveCamera()->basis.forward * STEP;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord += appWin.getActiveCamera()->basis.up * STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.i, ANGLE_STEP);
	appWin.getActiveShape()->transform();
}

void down(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->basis.coord -= appWin.getActiveCamera()->basis.forward * STEP;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord -= appWin.getActiveCamera()->basis.up * STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.i, -ANGLE_STEP);
	appWin.getActiveShape()->transform();
}

// Camera
void key_d(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveCamera()->roll(-ANGLE_YAW_PITCH_ROLL);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->yaw(ANGLE_YAW_PITCH_ROLL);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else {
		appWin.getActiveCamera()->basis.eye += appWin.getActiveCamera()->basis.right * STEP;
		appWin.getActiveCamera()->updateBasis();
	}
}

void key_a(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveCamera()->roll(ANGLE_YAW_PITCH_ROLL);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->yaw(-ANGLE_YAW_PITCH_ROLL);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else {
		appWin.getActiveCamera()->basis.eye -= appWin.getActiveCamera()->basis.right * STEP;
		appWin.getActiveCamera()->updateBasis();
	}
}

void key_w(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->pitch(-ANGLE_YAW_PITCH_ROLL);
	else if (e.key.mod & SDL_KMOD_SHIFT) {
		appWin.getActiveCamera()->basis.eye += appWin.getActiveCamera()->basis.up * STEP;
		appWin.getActiveCamera()->updateBasis();
	} else {
		appWin.getActiveCamera()->basis.eye += appWin.getActiveCamera()->basis.forward * STEP;
		appWin.getActiveCamera()->updateBasis();
	}
}

void key_s(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->pitch(ANGLE_YAW_PITCH_ROLL);
	else if (e.key.mod & SDL_KMOD_SHIFT) {
		appWin.getActiveCamera()->basis.eye -= appWin.getActiveCamera()->basis.up * STEP;
		appWin.getActiveCamera()->updateBasis();
	} else {
		appWin.getActiveCamera()->basis.eye -= appWin.getActiveCamera()->basis.forward * STEP;
		appWin.getActiveCamera()->updateBasis();
	}
}

void key_kp_6(AppWindow& appWin, SDL_Event& e) {
	float len = 0.f;
	if (e.key.mod & SDL_KMOD_CTRL) {
		Plane* plane = appWin.getActivePlane();
		if ( plane == nullptr )
			return;
		len = glsl::length(plane->basis.i);
		plane->basis.i = glsl::normalize(plane->basis.i) * (len + SIZE_STEP);
		len = glsl::length(plane->basis.i);
		switch (plane->type)
		{
		case ObjectType::SPHERE_PLANE:
			plane->basis.j = glsl::normalize(plane->basis.j) * len;
			plane->basis.k = glsl::normalize(plane->basis.k) * len;
			break;
		case ObjectType::CYLINDER_PLANE:
		case ObjectType::CONE_PLANE:
			plane->basis.k = glsl::normalize(plane->basis.k) * len;
			break;
		default:
			break;
		}
		printObjectInfo(plane);
	} else {
		Shape* shape = appWin.getActiveShape();
		if ( shape == nullptr )
			return;
		len = glsl::length(shape->basis.i);
		shape->basis.i = glsl::normalize(shape->basis.i) * (len + SIZE_STEP);
		shape->transform();
		printObjectInfo(shape);
	}
}

void key_kp_4(AppWindow& appWin, SDL_Event& e) {
	float len = 0.f;
	if (e.key.mod & SDL_KMOD_CTRL) {
		Plane* plane = appWin.getActivePlane();
		if ( plane == nullptr )
			return;
		len = glsl::length(plane->basis.i);
		plane->basis.i = glsl::normalize(plane->basis.i) * (len - SIZE_STEP);
		len = glsl::length(plane->basis.i);
		switch (plane->type)
		{
		case ObjectType::SPHERE_PLANE:
			plane->basis.j = glsl::normalize(plane->basis.j) * len;
			plane->basis.k = glsl::normalize(plane->basis.k) * len;
			break;
		case ObjectType::CYLINDER_PLANE:
		case ObjectType::CONE_PLANE:
			plane->basis.k = glsl::normalize(plane->basis.k) * len;
			break;
		default:
			break;
		}
		printObjectInfo(plane);
	} else {
		Shape* shape = appWin.getActiveShape();
		if ( shape == nullptr )
			return;
		len = glsl::length(shape->basis.i);
		shape->basis.i = glsl::normalize(shape->basis.i) * (len - SIZE_STEP);
		shape->transform();
		printObjectInfo(shape);
	}
}

void key_kp_8(AppWindow& appWin, SDL_Event& e) {
	float len = 0.f;
	if (e.key.mod & SDL_KMOD_CTRL) {
		Plane* plane = appWin.getActivePlane();
		if ( plane == nullptr )
			return;
		len = glsl::length(plane->basis.j);
		plane->basis.j = glsl::normalize(plane->basis.j) * (len + SIZE_STEP);
		len = glsl::length(plane->basis.j);
		switch (plane->type)
		{
		case ObjectType::SPHERE_PLANE:
			plane->basis.i = glsl::normalize(plane->basis.i) * len;
			plane->basis.k = glsl::normalize(plane->basis.k) * len;
			break;
		case ObjectType::CYLINDER_PLANE:
		case ObjectType::CONE_PLANE:
		default:
			break;
		}
		printObjectInfo(plane);
	} else {
		Shape* shape = appWin.getActiveShape();
		if ( shape == nullptr )
			return;
		len = glsl::length(shape->basis.j);
		shape->basis.j = glsl::normalize(shape->basis.j) * (len + SIZE_STEP);
		shape->transform();
		printObjectInfo(shape);
	}
}

void key_kp_2(AppWindow& appWin, SDL_Event& e) {
	float len = 0.f;
	if (e.key.mod & SDL_KMOD_CTRL) {
		Plane* plane = appWin.getActivePlane();
		if ( plane == nullptr )
			return;
		len = glsl::length(plane->basis.j);
		plane->basis.j = glsl::normalize(plane->basis.j) * (len - SIZE_STEP);
		len = glsl::length(plane->basis.j);
		switch (plane->type)
		{
		case ObjectType::SPHERE_PLANE:
			plane->basis.i = glsl::normalize(plane->basis.i) * len;
			plane->basis.k = glsl::normalize(plane->basis.k) * len;
			break;
		case ObjectType::CYLINDER_PLANE:
		case ObjectType::CONE_PLANE:
			break;
		default:
			break;
		}
		printObjectInfo(plane);
	} else {
		Shape* shape = appWin.getActiveShape();
		if ( shape == nullptr )
			return;
		len = glsl::length(shape->basis.j);
		shape->basis.j = glsl::normalize(shape->basis.j) * (len - SIZE_STEP);
		shape->transform();
		printObjectInfo(shape);
	}
}

void key_kp_9(AppWindow& appWin, SDL_Event& e) {
	float len = 0.f;
	if (e.key.mod & SDL_KMOD_CTRL) {
		Plane* plane = appWin.getActivePlane();
		if ( plane == nullptr )
			return;
		len = glsl::length(plane->basis.k);
		plane->basis.k = glsl::normalize(plane->basis.k) * (len + SIZE_STEP);
		len = glsl::length(plane->basis.k);
		switch (plane->type)
		{
		case ObjectType::SPHERE_PLANE:
			plane->basis.i = glsl::normalize(plane->basis.i) * len;
			plane->basis.j = glsl::normalize(plane->basis.j) * len;
			break;
		case ObjectType::CYLINDER_PLANE:
		case ObjectType::CONE_PLANE:
			plane->basis.i = glsl::normalize(plane->basis.i) * len;
			break;
		default:
			break;
		}
		printObjectInfo(plane);
	} else {
		Shape* shape = appWin.getActiveShape();
		if ( shape == nullptr )
			return;
		len = glsl::length(shape->basis.k);
		shape->basis.k = glsl::normalize(shape->basis.k) * (len + SIZE_STEP);
		shape->transform();
		printObjectInfo(shape);
	}
}

void key_kp_1(AppWindow& appWin, SDL_Event& e) {
	float len = 0.f;
	if (e.key.mod & SDL_KMOD_CTRL) {
		Plane* plane = appWin.getActivePlane();
		if ( plane == nullptr )
			return;
		len = glsl::length(plane->basis.k);
		plane->basis.k = glsl::normalize(plane->basis.k) * (len - SIZE_STEP);
		len = glsl::length(plane->basis.k);
		switch (plane->type)
		{
		case ObjectType::SPHERE_PLANE:
			plane->basis.i = glsl::normalize(plane->basis.i) * len;
			plane->basis.j = glsl::normalize(plane->basis.j) * len;
			break;
		case ObjectType::CYLINDER_PLANE:
		case ObjectType::CONE_PLANE:
			plane->basis.i = glsl::normalize(plane->basis.i) * len;
			break;
		default:
			break;
		}
		printObjectInfo(plane);
	} else {
		Shape* shape = appWin.getActiveShape();
		if ( shape == nullptr )
			return;
		len = glsl::length(shape->basis.k);
		shape->basis.k = glsl::normalize(shape->basis.k) * (len - SIZE_STEP);
		shape->transform();
		printObjectInfo(shape);
	}
}

void tab(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.setActivePlane(-1); //appWin.setActiveCamera(-1);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.setActivePlane(1); //appWin.setActiveCamera(1);
	// else if (e.key.mod & SDL_KMOD_CTRL & SDL_KMOD_ALT & SDL_KMOD_SHIFT)
	// 	appWin.setActivePlane(-1);
	// else if (e.key.mod & SDL_KMOD_CTRL & SDL_KMOD_ALT)
	// 	appWin.setActivePlane(1);
	else if (e.key.mod & SDL_KMOD_SHIFT) {
		appWin.setActiveShape(-1);
		appWin.blas_index = 0;
	} else {
		appWin.setActiveShape(1);
		appWin.blas_index = 0;
	}
}

void key_c(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_SHIFT) {
		appWin.setActiveCamera(-1);
	} else {
		appWin.setActiveCamera(1);
	}
}

void key_l(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_SHIFT) {
		appWin.setActiveLight(-1);
	} else {
		appWin.setActiveLight(1);
	}
}

void key_i(AppWindow& appWin, SDL_Event& e) {
	(void) e;
	printActiveObjectsInfo(appWin);
}

void key_down_handler(AppWindow& appWin, SDL_Event& e) {
	bool restartRender = false;
	switch (e.key.scancode)
	{
	case SDL_SCANCODE_RIGHT:
	case SDL_SCANCODE_LEFT:
	case SDL_SCANCODE_UP:
	case SDL_SCANCODE_DOWN:
	case SDL_SCANCODE_D:
	case SDL_SCANCODE_A:
	case SDL_SCANCODE_W:
	case SDL_SCANCODE_S:
	case SDL_SCANCODE_C:
	case SDL_SCANCODE_KP_6:
	case SDL_SCANCODE_KP_4:
	case SDL_SCANCODE_KP_8:
	case SDL_SCANCODE_KP_2:
	case SDL_SCANCODE_KP_9:
	case SDL_SCANCODE_KP_1:
		restartRender = true;
		break;
	default:
		break;
	}

	restartRender = restartRender && appWin.p_rt_renderer->isRenderEnabled();

	if (restartRender)
		appWin.p_rt_renderer->stopRender();

	switch (e.key.scancode)
	{
	case SDL_SCANCODE_KP_PLUS:
		appWin.blas_index = appWin.blas_index == appWin.getActiveShape()->blas->getFeafs() - 1 ? 0 : appWin.blas_index + 1;
		if (appWin.getActiveShape()->isFlagSet(DRAW_PART_BLAS))
			Logger::log(DEBUG, "Current BLAS elevmet index:", appWin.blas_index);
		break;
	case SDL_SCANCODE_KP_MINUS:
		appWin.blas_index = appWin.blas_index == 0 ? appWin.getActiveShape()->blas->getFeafs() - 1 : appWin.blas_index - 1;
		if (appWin.getActiveShape()->isFlagSet(DRAW_PART_BLAS))
			Logger::log(INFO, "Current BLAS elevmet index", appWin.blas_index);
		break;
	case SDL_SCANCODE_RIGHT:
			rigth(appWin, e);
		break;
	case SDL_SCANCODE_LEFT:
			left(appWin, e);
		break;
	case SDL_SCANCODE_UP:
			up(appWin, e);
		break;
	case SDL_SCANCODE_DOWN:
			down(appWin, e);
		break;
	case SDL_SCANCODE_D:
			key_d(appWin, e);
		break;
	case SDL_SCANCODE_A:
			key_a(appWin, e);
		break;
	case SDL_SCANCODE_W:
			key_w(appWin, e);
		break;
	case SDL_SCANCODE_S:
			key_s(appWin, e);
		break;
	case SDL_SCANCODE_TAB:
			tab(appWin, e);
		break;
	case SDL_SCANCODE_C:
			key_c(appWin, e);
		break;
	case SDL_SCANCODE_L:
			key_l(appWin, e);
		break;
	case SDL_SCANCODE_I:
			key_i(appWin, e);
		break;
	case SDL_SCANCODE_KP_6: // i+
			key_kp_6(appWin, e);
		break;
	case SDL_SCANCODE_KP_4: // i-
			key_kp_4(appWin, e);
		break;
	case SDL_SCANCODE_KP_8: // j+
			key_kp_8(appWin, e);
		break;
	case SDL_SCANCODE_KP_2: // j-
			key_kp_2(appWin, e);
		break;
	case SDL_SCANCODE_KP_9: // k+
			key_kp_9(appWin, e);
		break;
	case SDL_SCANCODE_KP_1: // k-
			key_kp_1(appWin, e);
		break;
	default:
		break;
	}

	if (restartRender)
		appWin.p_rt_renderer->startRender(appWin.p_world->threads_N);
}
