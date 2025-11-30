#pragma once

#include "graphics.hpp"
#include "object.hpp"

#define INFO_TTF "./RT/assets/OpenSans_Condensed-ExtraBold.ttf"
#define INFO_TTF_SIZE 12
#define INFO_TTF_COLOR 0xffffff6f

class Information
{
private:
	TTF_TextEngine* p_text_engine = nullptr;
	TTF_Font* p_font = nullptr;
	TTF_Text* p_text = nullptr;
	// SDL_Texture* p_texture = nullptr;
public:
	Information();
	~Information();

	bool init(SDL_Renderer*);
	void setText(Object*);
	TTF_Text* getText();
};
