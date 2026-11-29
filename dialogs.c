#include <SDL3/SDL.h>

#include "lvleditor.h"
#include "saveload.h"

void SDLCALL FileOpenCallback(void *userdata, const char *const *file, int filter) {
	if (file) {
		if (*file) {
			levelfile = SDL_IOFromFile(*file, "rb");
			if (!levelfile) {
				SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Failed to open file %s: %s", *file, SDL_GetError());
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to open file %s: %s", *file, SDL_GetError());
				PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				return;
			}

			if (SDL_ReadIO(levelfile, leveldat_buffer, LEVEL_COUNT*LEVEL_BYTES) == LEVEL_COUNT*LEVEL_BYTES) {
				LoadLevelPack();
			} else {
				SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Failed to read the level file - is the file correct?");
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to read the level file - is the file correct?");
				PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				return;
			}

			if (!SDL_CloseIO(levelfile)) {
				SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Failed to close file %s: %s", *file, SDL_GetError());
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to close file %s: %s", *file, SDL_GetError());
			}

			SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Loaded file %s", *file);
			PROGRAM_FLAGS |= FLAG_REDRAWSCR;
		}

	} else {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "File Open dialog error: %s", SDL_GetError());
	}
}

void SDLCALL FileSaveCallback(void *userdata, const char *const *file, int filter) {
	if (file) {
		if (*file) {
			levelfile = SDL_IOFromFile(*file, "wb");
			if (!levelfile) {
				SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Failed to open file for save %s: %s", *file, SDL_GetError());
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to open file for save %s: %s", *file, SDL_GetError());
				PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				return;
			}

			SaveLevelPack();
			if (SDL_WriteIO(levelfile, leveldat_buffer, LEVEL_COUNT*LEVEL_BYTES) != LEVEL_COUNT*LEVEL_BYTES) {
				SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Failed to write to the level file: %s", SDL_GetError());
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to write to the level file %s", SDL_GetError());
				PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				return;
			}

			if (!SDL_CloseIO(levelfile)) {
				SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Failed to close file %s: %s", *file, SDL_GetError());
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to close file %s: %s", *file, SDL_GetError());
			}

			SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Saved file %s", *file);
			PROGRAM_FLAGS |= FLAG_REDRAWSCR;
			PROGRAM_FLAGS &= ~FLAG_NOTSAVED;
		}

	} else {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "File Save dialog error: %s", SDL_GetError());
	}
}

Uint8 ShowUnsavedDialog(void) {
	SDL_MessageBoxButtonData buttons[] = {
		{ 0, 1, "Yes" },
		{ SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 2, "No" },
		//{ SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 3, "Cancel" }
	};

	SDL_MessageBoxData box = { 0 };
	box.flags = SDL_MESSAGEBOX_WARNING;
	box.window = window;
	box.title = "Are you sure?";
	box.message = "There are unsaved changes. Proceed?";
	box.numbuttons = SDL_arraysize(buttons);
	box.buttons = buttons;

	int returnValue = 0;
	if (SDL_ShowMessageBox(&box, &returnValue)) {
		return returnValue;
	} else {
		SDL_Log("Message box failed: %s", SDL_GetError());
		return 0;
	}
}
