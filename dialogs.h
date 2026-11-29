#include <SDL3/SDL.h>

#ifndef __DIALOGS_H__
#define __DIALOGS_H__

void SDLCALL FileOpenCallback(void *userdata, const char *const *file, int filter);
void SDLCALL FileSaveCallback(void *userdata, const char *const *file, int filter);

/**
 * Show a confirmation dialog about unsaved changes
 */
Uint8 ShowUnsavedDialog(void);

#endif
