#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_stdinc.h>
#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "main.h"
#include "info.h"
#include "tile.h"
#include "visual.h"
#include "dialogs.h"
#include "saveload.h"

const char tileNames[TILE_COUNT][64] = {
	[TILE_NONE] = "Blank",
	[TILE_ZONK] = "Zonk",
	[TILE_BASE] = "Base",
	[TILE_MURPHY] = "Murphy (player spawn point)",
	[TILE_INFOTRON] = "Infotron",
	[TILE_RAM] = "1x1 RAM Chip",
	[TILE_HARDWARE_BLOCK] = "Hardware (Solid block)",
	[TILE_EXIT] = "Exit",
	[TILE_ORANGEDISK] = "Utility Disk (Orange/Dropdown)",
	[TILE_PORT_LEFTRIGHT] = "Port (Left to Right)",
	[TILE_PORT_UPDOWN] = "Port (Up to Down)",
	[TILE_PORT_RIGHTLEFT] = "Port (Right to Left)",
	[TILE_PORT_DOWNUP] = "Port (Down to Up)",
	[TILE_SPORT_LEFTRIGHT] = "Special Port (Left to Right)",
	[TILE_SPORT_UPDOWN] = "Special Port (Up to Down)",
	[TILE_SPORT_RIGHTLEFT] = "Special Port (Right to Left)",
	[TILE_SPORT_DOWNUP] = "Special Port (Down to Up)",
	[TILE_SNIKSNAK] = "Snik Snak",
	[TILE_YELLOWDISK] = "Utility Disk (Yellow/Pushable)",
	[TILE_TERMINAL] = "Terminal",
	[TILE_REDDISK] = "Utility Disk (Red/Collectible)",
	[TILE_PORT_VERTICAL] = "Port (Vertical)",
	[TILE_PORT_HORIZONTAL] = "Port (Horizontal)",
	[TILE_PORT_CROSS] = "Port (Cross)",
	[TILE_ELECTRON] = "Electron",
	[TILE_BUG] = "Bug",
	[TILE_RAM_HORIZONTAL_LEFT] = "2x1 RAM Chip (Left half)",
	[TILE_RAM_HORIZONTAL_RIGHT] = "2x1 RAM Chip (Right half)",
	[TILE_HARDWARE_RADIAL] = "Hardware (Radial Capacitor)",
	[TILE_HARDWARE_GREEN] = "Hardware (Green light)",
	[TILE_HARDWARE_BLUE] = "Hardware (Blue light)",
	[TILE_HARDWARE_RED] = "Hardware (Red light)",
	[TILE_HARDWARE_STRIPES] = "Hawrdware (Stripes)",
	[TILE_HARDWARE_RESISTOR1] = "Hardware (Resistor 1)",
	[TILE_HARDWARE_CAPACITOR] = "Hardware (Capacitor)",
	[TILE_HARDWARE_RESISTOR2] = "Hardware (Resistor 2)",
	[TILE_HARDWARE_RESISTOR3] = "Hardware (Resistor 3)",
	[TILE_HARDWARE_RESISTOR4] = "Hardware (Resistor 4)",
	[TILE_RAM_VERTICAL_TOP] = "1x2 RAM Chip (Top half)",
	[TILE_RAM_VERTICAL_BOTTOM] = "1x2 RAM Chip (Bottom half)",
	[TILE_INVISIBLE] = "Invisible wall"
};

Uint16 window_width = 640;
Uint16 window_height = 400;

SDL_Window *window = 0;
SDL_Renderer *renderer = 0;
SDL_Surface *font = 0;
SDL_Texture *font_texture = 0;
SDL_IOStream *levelfile = 0;
const char *BasePath = 0;

char Status_bar_msg[STATUSBAR_MSG_LEN] = { 0 };

SDL_FRect NewFile_button = {0, 0, 32, 32};
SDL_FRect OpenFile_button = {32, 0, 32, 32};
SDL_FRect SaveFile_button = {64, 0, 32, 32};
SDL_FRect Level_Image = { 0, 32, LEVEL_TEXTURE_W, LEVEL_TEXTURE_H };
SDL_FRect Status_bar = {0};

SDL_Point LevelCursor = { 0 };
Uint8 TitleCursor = 0;
Uint8 CUR_LEVEL = 0;

enum PROGRAM_FLAG PROGRAM_FLAGS = FLAG_REDRAWSCR|FLAG_REDRAWLVL;

enum Tile SelectedTileType = TILE_NONE;

SDL_Surface *tiles[TILE_COUNT] = {0};
SDL_Texture *tiletextures[TILE_COUNT] = {0};

Uint8 leveldat_buffer[LEVEL_COUNT*LEVEL_BYTES] = { 0 };
level_t levels[LEVEL_COUNT] = { 0 };

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
	BasePath = SDL_GetBasePath();
	if (!BasePath) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Base Path cannot be retrieved: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_CreateWindowAndRenderer("Supaplex Level Editor", window_width, window_height, 0, &window, &renderer)) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window and renderer: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_SetRenderLogicalPresentation(renderer, window_width, window_height, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	//Images loading
	font = LoadImage("graphics/unifont.png");
	tiles[TILE_ZONK] = LoadImage("graphics/zonk.png");
	tiles[TILE_BASE] = LoadImage("graphics/base.png");
	tiles[TILE_BUG] = LoadImage("graphics/bug.png");
	tiles[TILE_MURPHY] = LoadImage("graphics/murphy.png");
	tiles[TILE_INFOTRON] = LoadImage("graphics/infotron.png");
	tiles[TILE_EXIT] = LoadImage("graphics/exit.png");
	tiles[TILE_SNIKSNAK] = LoadImage("graphics/sniksnak.png");
	tiles[TILE_ELECTRON] = LoadImage("graphics/electron.png");

	//UTILITY DISKS
	tiles[TILE_ORANGEDISK] = LoadImage("graphics/disk_orange.png");
	tiles[TILE_YELLOWDISK] = LoadImage("graphics/disk_yellow.png");
	tiles[TILE_TERMINAL] = LoadImage("graphics/terminal.png");
	tiles[TILE_REDDISK] = LoadImage("graphics/disk_red.png");

	//PORTS
	tiles[TILE_PORT_LEFTRIGHT] = LoadImage("graphics/port_left_to_right.png");
	tiles[TILE_PORT_UPDOWN] = LoadImage("graphics/port_up_to_down.png");
	tiles[TILE_PORT_RIGHTLEFT] = LoadImage("graphics/port_right_to_left.png");
	tiles[TILE_PORT_DOWNUP] = LoadImage("graphics/port_down_to_up.png");
	tiles[TILE_PORT_CROSS] = LoadImage("graphics/port_cross.png");
	tiles[TILE_PORT_HORIZONTAL] = LoadImage("graphics/port_horizontal.png");
	tiles[TILE_PORT_VERTICAL] = LoadImage("graphics/port_vertical.png");

	//SPECIAL PORTS
	tiles[TILE_SPORT_LEFTRIGHT] = LoadImage("graphics/port_special_left_to_right.png");
	tiles[TILE_SPORT_UPDOWN] = LoadImage("graphics/port_special_up_to_down.png");
	tiles[TILE_SPORT_RIGHTLEFT] = LoadImage("graphics/port_special_right_to_left.png");
	tiles[TILE_SPORT_DOWNUP] = LoadImage("graphics/port_special_down_to_up.png");

	//RAM
	tiles[TILE_RAM] = LoadImage("graphics/ram.png");
	tiles[TILE_RAM_HORIZONTAL_LEFT] = LoadImage("graphics/ram_left.png");
	tiles[TILE_RAM_HORIZONTAL_RIGHT] = LoadImage("graphics/ram_right.png");
	tiles[TILE_RAM_VERTICAL_TOP] = LoadImage("graphics/ram_top.png");
	tiles[TILE_RAM_VERTICAL_BOTTOM] = LoadImage("graphics/ram_bottom.png");

	//HARDWARE
	tiles[TILE_HARDWARE_BLOCK] = LoadImage("graphics/hardware_block.png");
	tiles[TILE_HARDWARE_RADIAL] = LoadImage("graphics/hardware_radial.png");
	tiles[TILE_HARDWARE_GREEN] = LoadImage("graphics/hardware_green.png");
	tiles[TILE_HARDWARE_BLUE] = LoadImage("graphics/hardware_blue.png");
	tiles[TILE_HARDWARE_RED] = LoadImage("graphics/hardware_red.png");
	tiles[TILE_HARDWARE_STRIPES] = LoadImage("graphics/hardware_stripes.png");
	tiles[TILE_HARDWARE_RESISTOR1] = LoadImage("graphics/hardware_resistor1.png");
	tiles[TILE_HARDWARE_CAPACITOR] = LoadImage("graphics/hardware_capacitor.png");
	tiles[TILE_HARDWARE_RESISTOR2] = LoadImage("graphics/hardware_resistor2.png");
	tiles[TILE_HARDWARE_RESISTOR3] = LoadImage("graphics/hardware_resistor3.png");
	tiles[TILE_HARDWARE_RESISTOR4] = LoadImage("graphics/hardware_resistor4.png");

	//Convert all loaded surfaces to textures
	font_texture = SDL_CreateTextureFromSurface(renderer, font);
	if (!font_texture) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create font texture: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	for (int i = 0; i < TILE_COUNT; i++) {
		if (tiles[i]) {
			tiletextures[i] = SDL_CreateTextureFromSurface(renderer, tiles[i]);
			if (!tiletextures[i]) {
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create tile texture %d: %s", i, SDL_GetError());
				return SDL_APP_FAILURE;
			}
		}
	}

	level_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, LEVEL_TEXTURE_W, LEVEL_TEXTURE_H);
	if (!level_texture) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create level texture: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}
	SDL_SetTextureBlendMode(level_texture, SDL_BLENDMODE_BLEND);

	ClearLevelPack();

	Status_bar.h = 20;
	Status_bar.y = window_height - Status_bar.h;
	Status_bar.w = window_width;
	SDL_snprintf(Status_bar_msg, 0xff, "Welcome to the Supaplex Level Editor! Open a level pack or start drawing");

	//Load file from CLI (if given)
	if (argc > 1) {
		const char *const cli_file[2] = { argv[1], 0 };
		FileOpenCallback(NULL, cli_file, 0);
	}

	PROGRAM_FLAGS |= FLAG_REDRAWSCR;
	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	switch (event->type) {
		case SDL_EVENT_QUIT:
			if (PROGRAM_FLAGS & FLAG_NOTSAVED){
				if (ShowUnsavedDialog() == DIALOG_YES)
					return SDL_APP_SUCCESS;
				else
					return SDL_APP_CONTINUE;
			} else {
				return SDL_APP_SUCCESS;
			}
		case SDL_EVENT_KEY_DOWN: //Keyboard buttons
			if (PROGRAM_FLAGS & FLAG_TITLEEDIT){
				//Doing the keyboard input for the Level Title
				SDL_Keycode keycode = SDL_GetKeyFromScancode(event->key.scancode, event->key.mod, 0);
				char *title = levels[CUR_LEVEL].title;
				Uint8 len = SDL_strnlen(title, 23);
				if (TitleCursor > len) TitleCursor = len;
				switch (keycode) {
					case SDLK_RIGHT:
						if (TitleCursor < len)
							TitleCursor++;
						break;
					case SDLK_LEFT:
						if (TitleCursor)
							TitleCursor--;
						break;
					case SDLK_BACKSPACE:
						if (TitleCursor) {
							SDL_memmove(&title[TitleCursor - 1], &title[TitleCursor], 24 - TitleCursor);
							TitleCursor--;
						}
						break;
					case SDLK_DELETE:
						if (TitleCursor < len)
							SDL_memmove(&title[TitleCursor], &title[TitleCursor + 1], 23 - TitleCursor);
						break;
					case SDLK_ESCAPE:
					case SDLK_RETURN:
						SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Edited Level's title");
						PROGRAM_FLAGS &= ~FLAG_TITLEEDIT;
						break;
					default:
						if ((keycode > 0x1f) && (keycode < 0x7f) && (len < 23) && (TitleCursor <= len)) {
							SDL_memmove(&title[TitleCursor + 1], &title[TitleCursor], 23 - TitleCursor);
							title[TitleCursor] = SDL_toupper(keycode);
							TitleCursor++;
						}
				}
				title[23] = 0;
				PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				break;
			}

			if (PROGRAM_FLAGS & FLAG_SPORTEDIT) {
				//Doing the keyboard input for the Special Ports editing
				SDL_Keycode keycode = SDL_GetKeyFromScancode(event->key.scancode, event->key.mod, 0);
				level_t *l = &levels[CUR_LEVEL];
				switch (keycode) {
					case SDLK_UP:
						if (TitleCursor)
							TitleCursor--;
						break;
					case SDLK_DOWN:
						if (TitleCursor < (MAX_SPECIALPORTS - 1))
							TitleCursor++;
						break;
					case SDLK_E:
						if (TitleCursor < l->specialports_count)
							l->specialports[TitleCursor].freeze_enemies = !l->specialports[TitleCursor].freeze_enemies;
						break;
					case SDLK_G:
						if (TitleCursor < l->specialports_count)
							l->specialports[TitleCursor].grav = !l->specialports[TitleCursor].grav;
						break;
					case SDLK_F:
						if (TitleCursor < l->specialports_count)
							l->specialports[TitleCursor].freeze_zonks = l->specialports[TitleCursor].freeze_zonks ? 0 : 2; //Yes, 2, this is not a mistake!
						break;
					case SDLK_P:
					case SDLK_ESCAPE:
					case SDLK_RETURN:
						PROGRAM_FLAGS &= ~FLAG_SPORTEDIT;
						SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Edited Special Ports");
						break;
				}
				PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				break;
			}

			//Listen for the Editor buttons
			switch (event->key.scancode) {
				case SDL_SCANCODE_UP:
					if (LevelCursor.y) LevelCursor.y--;
					break;
				case SDL_SCANCODE_DOWN:
					if (LevelCursor.y < (LEVEL_HEIGHT - 1)) LevelCursor.y++;
					break;
				case SDL_SCANCODE_RIGHT:
					if (LevelCursor.x < (LEVEL_WIDTH - 1)) LevelCursor.x++;
					break;
				case SDL_SCANCODE_LEFT:
					if (LevelCursor.x > 0) LevelCursor.x--;
					break;
				case SDL_SCANCODE_Z: //Previous tile type
					if (SelectedTileType > TILE_NONE)
						SelectedTileType--; // previous tile
					break;
				case SDL_SCANCODE_X: //Next tile type
					if (SelectedTileType < (TILE_COUNT - 1))
						(SelectedTileType)++; // next tile
					break;
				case SDL_SCANCODE_SPACE: //place tile
					PlaceTile(LevelCursor.x, LevelCursor.y, SelectedTileType);
					break;
				case SDL_SCANCODE_G: //toggle gravity
					levels[CUR_LEVEL].gravity = !levels[CUR_LEVEL].gravity;
					PROGRAM_FLAGS |= FLAG_NOTSAVED;
					break;
				case SDL_SCANCODE_F: //toggle zonk gravity
					levels[CUR_LEVEL].freeze_zonks = (levels[CUR_LEVEL].freeze_zonks) ? 0 : 2; //Yes, 2, this is not a mistake!
					PROGRAM_FLAGS |= FLAG_NOTSAVED;
					break;
				case SDL_SCANCODE_A: //-1 infotron requirement
					if (levels[CUR_LEVEL].infotrons_count)
						levels[CUR_LEVEL].infotrons_count--;
					PROGRAM_FLAGS |= FLAG_NOTSAVED;
					break;
				case SDL_SCANCODE_S: //+1 infotron requirement
					levels[CUR_LEVEL].infotrons_count++;
					PROGRAM_FLAGS |= FLAG_NOTSAVED;
					break;
				case SDL_SCANCODE_L: //Go into title editing mode
					TitleCursor = 0;
					SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Editing level's title...");
					PROGRAM_FLAGS |= FLAG_TITLEEDIT|FLAG_NOTSAVED;
					break;
				case SDL_SCANCODE_P: //Go into Special Port editing mode
					TitleCursor = 0;
					SDL_snprintf(Status_bar_msg, STATUSBAR_MSG_LEN, "Editing Special Ports... Toggle [G]ravity, Zonks [F]reeze or [E]nemy Freeze");
					PROGRAM_FLAGS |= FLAG_SPORTEDIT|FLAG_NOTSAVED;
					break;
				case SDL_SCANCODE_PAGEUP:
					if (CUR_LEVEL > 0) {
						CUR_LEVEL--;
						PROGRAM_FLAGS |= FLAG_REDRAWLVL;
					}
					break;
				case SDL_SCANCODE_PAGEDOWN:
					if (CUR_LEVEL < 110) {
						CUR_LEVEL++;
						PROGRAM_FLAGS |= FLAG_REDRAWLVL;
					}
					break;
				case SDL_SCANCODE_ESCAPE:
					if (PROGRAM_FLAGS & FLAG_NOTSAVED){
						if (ShowUnsavedDialog() == DIALOG_YES)
							return SDL_APP_SUCCESS;
					} else {
						return SDL_APP_SUCCESS;
					}
					break;
				default:
					break;
			}
			PROGRAM_FLAGS |= FLAG_REDRAWSCR;
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN: //Mouse click
			const SDL_FPoint p = { event->button.x, event->button.y };

			if (SDL_PointInRectFloat(&p, &NewFile_button)) {
				if (PROGRAM_FLAGS & FLAG_NOTSAVED) {
					if (ShowUnsavedDialog() == DIALOG_YES) {
						ClearLevelPack();
						PROGRAM_FLAGS &= ~FLAG_NOTSAVED;
					}
				} else {
					ClearLevelPack();
				}
			}

			if (SDL_PointInRectFloat(&p, &OpenFile_button)) {
				if (PROGRAM_FLAGS & FLAG_NOTSAVED) {
					if (ShowUnsavedDialog() == DIALOG_YES) {
						SDL_ShowOpenFileDialog(FileOpenCallback, 0, window, 0, 0, 0, 0);
						PROGRAM_FLAGS &= ~FLAG_NOTSAVED;
					}
				} else {
					SDL_ShowOpenFileDialog(FileOpenCallback, 0, window, 0, 0, 0, 0);
				}
			}

			if (SDL_PointInRectFloat(&p, &SaveFile_button))
				SDL_ShowSaveFileDialog(FileSaveCallback, 0, window, 0, 0, 0);


			if (SDL_PointInRectFloat(&p, &Level_Image)) {
				if (PROGRAM_FLAGS & (FLAG_TITLEEDIT|FLAG_SPORTEDIT)) break;

				LevelCursor.x = (p.x - Level_Image.x) / TILE_SIZE;
				LevelCursor.y = (p.y - Level_Image.y) / TILE_SIZE;
				PlaceTile(LevelCursor.x, LevelCursor.y, SelectedTileType);
				PROGRAM_FLAGS |= FLAG_REDRAWSCR|FLAG_REDRAWLVL;
			}
			break;
		case SDL_EVENT_MOUSE_WHEEL: //Scroll wheel
			float scroll_v = event->wheel.y;
			if (scroll_v > 0) {
				if (SelectedTileType < (TILE_COUNT - 1)) {
					(SelectedTileType)++; // next tile
					PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				}

			} else if (scroll_v < 0) {
				if (SelectedTileType > TILE_NONE) {
					SelectedTileType--; // previous tile
					PROGRAM_FLAGS |= FLAG_REDRAWSCR;
				}
			}
			break;
	}

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
	if (!(PROGRAM_FLAGS & FLAG_REDRAWSCR))
		return SDL_APP_CONTINUE;

	if (PROGRAM_FLAGS & FLAG_REDRAWLVL)
		RenderLevelTexture(renderer);

	// Clear canvas
	SDL_SetRenderDrawColor(renderer, 0x3f, 0x3f, 0x3f, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);

	Uint8 textcolor = 0xff;

	// New file
	SDL_SetRenderDrawColor(renderer, 0, 0, 0xff, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(renderer, &NewFile_button);
	RenderText(renderer, NewFile_button.x + 4, NewFile_button.y + 4, "New", textcolor, textcolor, textcolor);

	// Open file
	SDL_SetRenderDrawColor(renderer, 0, 0xff, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(renderer, &OpenFile_button);
	RenderText(renderer, OpenFile_button.x + 4, OpenFile_button.y + 4, "Opn", textcolor, textcolor, textcolor);

	// Save file
	SDL_SetRenderDrawColor(renderer, 0xff, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(renderer, &SaveFile_button);
	RenderText(renderer, SaveFile_button.x + 4, SaveFile_button.y + 4, "Sav", textcolor, textcolor, textcolor);

	level_t *l = &levels[CUR_LEVEL];

	// Level title
	const Uint8 str_size = 64;
	char str[str_size];
	Uint8 *tile = &l->field[LevelCursor.y*LEVEL_WIDTH + LevelCursor.x];
	SDL_snprintf(str, str_size, "[L]evel %03d (PgUp/PgDn): %.23s", CUR_LEVEL + 1, l->title);
	RenderText(renderer, 128, 0, str, textcolor, textcolor, textcolor);
	//Text Cursor
	if (PROGRAM_FLAGS & FLAG_TITLEEDIT) {
		SDL_FRect caret = { 328 + TitleCursor*8, 0, 1, 16 };
		SDL_SetRenderDrawColor(renderer, 0, 0xff, 0xff, SDL_ALPHA_OPAQUE);
		SDL_RenderFillRect(renderer, &caret);
	}

	// Selected Tile info
	SDL_snprintf(str, str_size, "Selected tile (Z/X): %d - %s", SelectedTileType, tileNames[SelectedTileType]);
	RenderText(renderer, 128, 16, str, textcolor, textcolor, textcolor);

	// Level itself
	SDL_RenderTexture(renderer, level_texture, 0, &Level_Image);

	// Field cursor
	if (!(PROGRAM_FLAGS & (FLAG_TITLEEDIT|FLAG_SPORTEDIT))) {
		SDL_FRect LevelCursor_rect = { (Level_Image.x + LevelCursor.x * TILE_SIZE), (Level_Image.y + LevelCursor.y * TILE_SIZE), TILE_SIZE, TILE_SIZE };
		SDL_SetRenderDrawColor(renderer, 0, 0xff, 0xff, SDL_ALPHA_OPAQUE);
		SDL_RenderRect(renderer, &LevelCursor_rect);
	}

	SDL_snprintf(str, str_size, "Tile x%02dy%02d: %02d - %s", LevelCursor.x, LevelCursor.y, *tile, tileNames[*tile]);
	RenderText(renderer, 0, 0 + Level_Image.y +  LEVEL_TEXTURE_H, str, textcolor, textcolor, textcolor);

	// Gravity
	SDL_snprintf(str, str_size, "[G]ravity: %s", l->gravity ? "On" : "Off");
	RenderText(renderer, 0, 16 + Level_Image.y + LEVEL_TEXTURE_H, str, textcolor, textcolor, textcolor);

	// Version byte
	SDL_snprintf(str, str_size, "Version: %d (0x%02X)", l->version, l->version);
	RenderText(renderer, 0, 32 + Level_Image.y + LEVEL_TEXTURE_H, str, textcolor, textcolor, textcolor);

	// Zonks freeze state
	SDL_snprintf(str, str_size, "Zonks are %s", l->freeze_zonks ? "[f]rozen" : "un[f]rozen");
	RenderText(renderer, 0, 48 + Level_Image.y + LEVEL_TEXTURE_H, str, textcolor, textcolor, textcolor);

	// Number of infotrons
	SDL_snprintf(str, str_size, "Infotrons: %d (A/S)", l->infotrons_count);
	RenderText(renderer, 0, 64 + Level_Image.y + LEVEL_TEXTURE_H, str, textcolor, textcolor, textcolor);

	// Special Ports info
	SDL_snprintf(str, str_size, "Special [P]orts: %d", l->specialports_count);
	RenderText(renderer, 0, 80 + Level_Image.y + LEVEL_TEXTURE_H, str, textcolor, textcolor, textcolor);
	for (Uint8 port = 0; port < MAX_SPECIALPORTS; port++) {
		Uint16 tilepos = (l->specialports[port].hi << 8) | l->specialports[port].lo;
		tilepos /= 2;
		SDL_snprintf(str, str_size, "%2d: x%02d y%02d %1s %2s %2s", port + 1, (tilepos % LEVEL_WIDTH), (tilepos / LEVEL_WIDTH), \
			(l->specialports[port].grav ? "G" : ""), (l->specialports[port].freeze_zonks ? "FZ" : ""), (l->specialports[port].freeze_enemies ? "FE" : ""));
		Uint8 row = port / 5;
		textcolor = (port < l->specialports_count) ? 0x9f : 0x1f;
		Uint16 posX = (200 + row*176);
		Uint16 posY = ((16 + Level_Image.y + LEVEL_TEXTURE_H) + port*16 - (row * 80));
		RenderText(renderer, posX, posY, str, textcolor, textcolor, textcolor);

	}
	// Editing Cursor
	if (PROGRAM_FLAGS & FLAG_SPORTEDIT) {
		Uint8 row = TitleCursor / 5;
		Uint16 posX = (200 + row*176);
		Uint16 posY = ((16 + Level_Image.y + LEVEL_TEXTURE_H) + TitleCursor*16 - (row * 80));
		SDL_FRect cursor = { (posX - 2), posY, (SDL_strlen(str)*8 + 4), 18 };
		SDL_SetRenderDrawColor(renderer, 0, 0xff, 0xff, SDL_ALPHA_OPAQUE);
		SDL_RenderRect(renderer, &cursor);
	}

	//textcolor = 0x7f;
	//RenderText(renderer, 320, 384, "PgUp/PgDn to switch levels", textcolor, textcolor, textcolor);

	// Status bar
	textcolor = 0xff;
	RenderText(renderer, 8, window_height - 18, Status_bar_msg, textcolor, textcolor, textcolor);
	SDL_SetRenderDrawColor(renderer, 0xff, 0xff, 0xff, SDL_ALPHA_OPAQUE);
	SDL_RenderRect(renderer, &Status_bar);

	// Flush the image
	SDL_RenderPresent(renderer);
	PROGRAM_FLAGS &= ~FLAG_REDRAWSCR;
	return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	//Unload textures and images
	SDL_DestroyTexture(font_texture);
	SDL_DestroyTexture(level_texture);
	for (int i = 0; i < TILE_COUNT; i++) {
		SDL_DestroyTexture(tiletextures[i]);
	}

	SDL_DestroySurface(font);
	for (int i = 0; i < TILE_COUNT; i++) {
		SDL_DestroySurface(tiles[i]);
	}
}
