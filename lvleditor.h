#include <SDL3/SDL.h>

#include "info.h"

#ifndef __LEVELEDITOR_H__
#define __LEVELEDITOR_H__

extern Uint16 window_width;
extern Uint16 window_height;

extern SDL_Window *window;
extern SDL_Renderer *renderer;
extern SDL_Surface *font;
extern SDL_Texture *font_texture;
extern SDL_IOStream *levelfile;
extern const char *BasePath;

#define STATUSBAR_MSG_LEN 0x80
extern char Status_bar_msg[STATUSBAR_MSG_LEN];

extern enum PROGRAM_FLAG PROGRAM_FLAGS;

extern SDL_Surface *tiles[TILE_COUNT];
extern SDL_Texture *tiletextures[TILE_COUNT];
extern SDL_Texture *level_texture;
extern Uint8 leveldat_buffer[LEVEL_COUNT*LEVEL_BYTES];
extern level_t levels[LEVEL_COUNT];
extern Uint8 CUR_LEVEL;

#endif
