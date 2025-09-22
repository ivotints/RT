#include "graphics.hpp"
#include "menu_f.hpp"

bool m_exit(AppWindow* appWin) {
	(void)appWin;
	AppWindow::running = false;
	return true;
}

static const SDL_DialogFileFilter filters_png[] = {
	{ "PNG images",  "png" },
	{ "All files",   "*" }
};

static void SDLCALL callback(void* userdata, const char* const* filelist, int filter)
{
	(void)userdata;
    if (!filelist) {
        SDL_Log("An error occured: %s", SDL_GetError());
        return;
    } else if (!*filelist) {
        SDL_Log("The user did not select any file.");
        SDL_Log("Most likely, the dialog was canceled.");
        return;
    }

    while (*filelist) {
        SDL_Log("Full path to selected file: '%s'", *filelist);
        filelist++;
    }

	(void)filter;
    // if (filter < 0) {
    //     SDL_Log("The current platform does not support fetching "
    //             "the selected filter, or the user did not select"
    //             " any filter.");
    //     return;
    // } else if (filter < SDL_arraysize(filters_png)) {
    //     SDL_Log("The filter selected by the user is '%s' (%s).",
    //             filters_png[filter].pattern, filters_png[filter].name);
    //     return;
    // }
}

bool m_save_png(AppWindow* appWin) {
	SDL_ShowSaveFileDialog(callback, nullptr, appWin->p_window, filters_png, SDL_arraysize(filters_png), nullptr);
	return true;
}
