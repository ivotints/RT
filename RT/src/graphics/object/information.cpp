#include "logger.hpp"
#include "information.hpp"

Information::Information()
{}

Information::~Information()
{
	if (this->p_text)
		TTF_DestroyText(this->p_text);
	if (this->p_font)
		TTF_CloseFont(this->p_font);
	if (this->p_text_engine != nullptr)
		TTF_DestroyRendererTextEngine(this->p_text_engine);
}

bool Information::init(SDL_Renderer* p_renderer)
{
	this->p_text_engine = TTF_CreateRendererTextEngine(p_renderer);
	if (!this->p_text_engine) {
		Logger::log(ERROR, "Information - can't create renderer text engine", SDL_GetError());
		return false;
	} else
		Logger::log(DEBUG, "Information - create renderer text engine");
	this->p_font = TTF_OpenFont(INFO_TTF, INFO_TTF_SIZE);
	if (!this->p_font) {
		Logger::log(ERROR, "Information - can't open ttf", SDL_GetError());
		return false;
	} else
		Logger::log(DEBUG, "Information - open ttf", TTF);
	return true;
}

void Information::setText(Object* p_object) {
	if (!this->p_font) {
		Logger::log(ERROR, "Information - didn't init or has an error");
		return;
	}

	if (this->p_text != nullptr)
		TTF_DestroyText(this->p_text);
	std::string str = "Object information (type = " + std::to_string(p_object->type) + "):\n";
	str += "o: (x = " + std::to_string(p_object->basis.coord.x) \
						 + "; y = " + std::to_string(p_object->basis.coord.y) \
						 + "; z = " + std::to_string(p_object->basis.coord.z) + ")\n";
	str += "i: (x = " + std::to_string(p_object->basis.i.x) \
						 + "; y = " + std::to_string(p_object->basis.i.y) \
						 + "; z = " + std::to_string(p_object->basis.i.z) + ")\n";
	str += "j: (x = " + std::to_string(p_object->basis.j.x) \
						 + "; y = " + std::to_string(p_object->basis.j.y) \
						 + "; z = " + std::to_string(p_object->basis.j.z) + ")\n";
	str += "k: (x = " + std::to_string(p_object->basis.k.x) \
						 + "; y = " + std::to_string(p_object->basis.k.y) \
						 + "; z = " + std::to_string(p_object->basis.k.z) + ")";
	this->p_text = TTF_CreateText(this->p_text_engine, this->p_font, str.c_str(), 0);
	Color f_color;
	f_color.setPixelFormat(INFO_TTF_COLOR);
	TTF_SetTextColor(this->p_text, f_color.rgba.r, f_color.rgba.g, f_color.rgba.b, f_color.rgba.a);
}

TTF_Text* Information::getText() {
	return this->p_text;
}
