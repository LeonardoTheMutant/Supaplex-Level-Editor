#include <SDL3/SDL.h>

#include "lvleditor.h"
#include "saveload.h"
#include "info.h"

void ClearLevelPack(void) {
	for (Uint8 level = 0; level < LEVEL_COUNT; level++) {
		level_t *l = &levels[level];
		for (Uint8 row = 0; row < LEVEL_HEIGHT; row++) {
			switch (row) {
				case 0:
				case LEVEL_HEIGHT - 1:
					SDL_memset(&l->field[row*LEVEL_WIDTH], TILE_HARDWARE_BLOCK, LEVEL_WIDTH);
					break;
				default:
					for (Uint8 column = 0; column < LEVEL_WIDTH; column++) {
						switch (column) {
							case 0:
							case LEVEL_WIDTH - 1:
								l->field[row*LEVEL_WIDTH + column] = TILE_HARDWARE_BLOCK;
								break;
							default:
								l->field[row*LEVEL_WIDTH + column] = TILE_NONE;
								break;
						}
					}
					break;
			}
		}
		l->gravity = 0;
		l->version = 0x20;
		SDL_memset(l->title, 0, 24);
		l->freeze_zonks       = 0;
		l->infotrons_count    = 0;
		l->specialports_count = 0;
		for (Uint8 port = 0; port < 10; port++) {
			l->specialports->hi             = 0;
			l->specialports->lo             = 0;
			l->specialports->grav           = 0;
			l->specialports->freeze_zonks   = 0;
			l->specialports->freeze_enemies = 0;
		}
		l->demo = leveldat_buffer[(LEVEL_BYTES*level) + LVL_DEMO];
	}
	PROGRAM_FLAGS |= FLAG_REDRAWSCR|FLAG_REDRAWLVL;
}

void LoadLevelPack(void) {
	for (Uint8 level = 0; level < LEVEL_COUNT; level++) {
		level_t *l = &levels[level];
		SDL_memcpy(l->field, &leveldat_buffer[LEVEL_BYTES*level + LVL_FIELD], FIELD_SIZE);
		l->gravity = leveldat_buffer[(LEVEL_BYTES*level) + LVL_GRAVITY];
		l->version = leveldat_buffer[(LEVEL_BYTES*level) + LVL_VERSION];
		SDL_memcpy(l->title, &leveldat_buffer[(LEVEL_BYTES*level) + LVL_TITLE], 23);
		l->title[23] = 0;
		l->freeze_zonks       = leveldat_buffer[(LEVEL_BYTES*level) + LVL_ZONKS];
		l->infotrons_count    = leveldat_buffer[(LEVEL_BYTES*level) + LVL_INFOTRONS];
		l->specialports_count = leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS_COUNT];
		for (Uint8 port = 0; port < 10; port++) {
			l->specialports->hi             = leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 0];
			l->specialports->lo             = leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 1];
			l->specialports->grav           = leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 2];
			l->specialports->freeze_zonks   = leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 3];
			l->specialports->freeze_enemies = leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 4];
		}
		l->demo = leveldat_buffer[(LEVEL_BYTES*level) + LVL_DEMO];
	}
	PROGRAM_FLAGS |= FLAG_REDRAWSCR|FLAG_REDRAWLVL;
}

void SaveLevelPack(void) {
	for (Uint8 level = 0; level < LEVEL_COUNT; level++) {
		level_t *l = &levels[level];
		SDL_memcpy(&leveldat_buffer[LEVEL_BYTES*level + LVL_FIELD], l->field, FIELD_SIZE);
		leveldat_buffer[(LEVEL_BYTES*level) + LVL_GRAVITY] = l->gravity;
		leveldat_buffer[(LEVEL_BYTES*level) + LVL_VERSION] = l->version;
		SDL_memcpy(&leveldat_buffer[(LEVEL_BYTES*level) + LVL_TITLE], l->title, 23);
		leveldat_buffer[(LEVEL_BYTES*level) + LVL_ZONKS]       = l->freeze_zonks;
		leveldat_buffer[(LEVEL_BYTES*level) + LVL_INFOTRONS]   = l->infotrons_count;
		leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS_COUNT] = l->specialports_count;
		for (Uint8 port = 0; port < 10; port++) {
			leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 0] = l->specialports->hi;
			leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 1] = l->specialports->lo;
			leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 2] = l->specialports->grav;
			leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 3] = l->specialports->freeze_zonks;
			leveldat_buffer[(LEVEL_BYTES*level) + LVL_PORTS + 4] = l->specialports->freeze_enemies;
		}
		leveldat_buffer[(LEVEL_BYTES*level) + LVL_DEMO] = l->demo;
	}
	PROGRAM_FLAGS |= FLAG_REDRAWSCR;
}
