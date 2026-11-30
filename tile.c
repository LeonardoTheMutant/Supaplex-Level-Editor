#include <SDL3/SDL.h>

#include "main.h"
#include "info.h"

static Uint8 IsSpecialPortTile(Uint8 tiletype) {
	switch (tiletype) {
		case TILE_SPORT_LEFTRIGHT:
		case TILE_SPORT_UPDOWN:
		case TILE_SPORT_RIGHTLEFT:
		case TILE_SPORT_DOWNUP:
			return 1;
		default:
			return 0;
	}
}

static Uint8 GetSpecialPortIndex(const level_t *l, Uint8 x, Uint8 y) {
	Uint8 count = l->specialports_count;
	if (count > MAX_SPECIALPORTS)
		count = MAX_SPECIALPORTS;

	for (Uint8 port = 0; port < count; port++) {
		Uint16 coord = (l->specialports[port].hi << 8) | l->specialports[port].lo;

		coord /= 2;
		if (coord >= FIELD_SIZE)
			continue;

		if (((coord % LEVEL_WIDTH) == x) && ((coord / LEVEL_WIDTH) == y))
			return port;
	}

	return 0xff; //not found
}

void PlaceTile(Uint8 x, Uint8 y, enum Tile tiletype) {
	if ((x >= LEVEL_WIDTH) || (y >= LEVEL_HEIGHT))
		return;

	level_t *l = &levels[CUR_LEVEL];
	Uint16 tilepos = (y * LEVEL_WIDTH) + x;
	Uint8 *tile = &l->field[tilepos];

	Uint8 new_is_sport = IsSpecialPortTile(tiletype);
	Uint8 old_is_sport = IsSpecialPortTile(*tile);
	Uint8 port = GetSpecialPortIndex(l, x, y);

	// Replacing a Special Port with a Special Port
	// or replacing a Regular Tile with a Regular Tile
	if (!(old_is_sport ^ new_is_sport)) {
		*tile = tiletype;
		SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Placed a %s tile at x%02dy%02d", tileNames[tiletype], x, y);
		PROGRAM_FLAGS |= FLAG_REDRAWLVL|FLAG_NOTSAVED;
		return;
	}

	// Replacing a Special Port with a Regular Tile
	if (old_is_sport) {
		if (port != 0xFF) {
			Uint8 count = l->specialports_count;
			if (count > MAX_SPECIALPORTS)
				count = MAX_SPECIALPORTS;

			for (Uint8 i = port; (i + 1) < count; i++)
				l->specialports[i] = l->specialports[i + 1];
			l->specialports_count = count - 1;
			SDL_memset(&l->specialports[l->specialports_count], 0, sizeof(specialport_t));
		}
		*tile = tiletype;
		SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Placed a %s tile at x%dy%d", tileNames[tiletype], x, y);
		PROGRAM_FLAGS |= FLAG_REDRAWLVL|FLAG_NOTSAVED;
		return;
	}

	// Replacing a Regular Tile with Special Port
	if (port == 0xFF) {
		if (l->specialports_count >= MAX_SPECIALPORTS) {
			SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "There can only be %d special ports per level!", MAX_SPECIALPORTS);
			return;
		}

		specialport_t *sport = &l->specialports[l->specialports_count];
		tilepos *= 2;
		sport->hi             = (tilepos >> 8);
		sport->lo             = (tilepos & 0xFF);
		sport->grav           = 0;
		sport->freeze_zonks   = 0;
		sport->freeze_enemies = 0;
		l->specialports_count++;
	}

	*tile = tiletype;
	SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Placed a %s tile at x%dy%d", tileNames[tiletype], x, y);
	PROGRAM_FLAGS |= FLAG_REDRAWLVL|FLAG_NOTSAVED;
	return;
}
