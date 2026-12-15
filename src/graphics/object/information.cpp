#include "logger.hpp"
#include "information.hpp"

Information::Information()
{}

Information::~Information()
{}

bool Information::init(SDL_Renderer* p_renderer)
{
	(void)p_renderer;
	return true;
}

void Information::setText(Object* p_object) {
	(void)p_object;
}
