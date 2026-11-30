#include <SDL3/SDL.h>

#include "main.h"

SDL_Texture *level_texture = 0;

SDL_Surface* LoadImage(const char *filepath) {
	char *path = 0;
	SDL_asprintf(&path, "%s%s", BasePath, filepath);
	SDL_PathInfo fileinfo;
	SDL_Surface *img = 0;
	if (SDL_GetPathInfo(path, &fileinfo)) {
		if (fileinfo.type == SDL_PATHTYPE_FILE) {
			img = SDL_LoadSurface(path);
		}
	}
	if (img) {
		SDL_free(path);
		return img;
	} else {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load image %s: %s", path, SDL_GetError());
		SDL_free(path);
		return 0;
	}
}

void RenderText(SDL_Renderer *renderer, float x, float y, const char *text, float r, float g, float b) {
	if (!font_texture) return;
	SDL_SetTextureColorMod(font_texture, r, g, b);
	SDL_FRect dst_rect; //WHERE ON THE SCREEN we draw
	dst_rect.x = x;
	dst_rect.y = y;
	dst_rect.w = 8;
	dst_rect.h = 16;
	SDL_FRect src_rect; //FROM where IN THE TEXTURE we want to draw
	src_rect.y = 0;
	src_rect.w = 8,
	src_rect.h = 16;
	for (Uint8 c = 0; text[c]; c++){
		switch (text[c]) {
			case '\r':
			case '\n':
				continue;
			case '\t':
				dst_rect.x += 32;
				continue;
			default:
				src_rect.x = text[c] * 16;
				SDL_RenderTexture(renderer, font_texture, &src_rect, &dst_rect);
				dst_rect.x += 8;
				break;
		}
	}
}

void RenderLevelTexture(SDL_Renderer *renderer) {
	if (!level_texture) return;

	SDL_Texture *previous_target = SDL_GetRenderTarget(renderer);

	if (!SDL_SetRenderTarget(renderer, level_texture)) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to set level render target: %s", SDL_GetError());
		return;
	}

	SDL_SetRenderLogicalPresentation(renderer, LEVEL_TEXTURE_W, LEVEL_TEXTURE_H, SDL_LOGICAL_PRESENTATION_DISABLED);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);

	SDL_FRect dst_rect = { .w = TILE_SIZE, .h = TILE_SIZE };
	for (Uint8 y = 0; y < LEVEL_HEIGHT; y++) {
		for (Uint8 x = 0; x < LEVEL_WIDTH; x++) {
			Uint8 tile = levels[CUR_LEVEL].field[y*LEVEL_WIDTH + x];
			if (tile >= TILE_COUNT || !tiletextures[tile]) continue;
			dst_rect.x = x * TILE_SIZE;
			dst_rect.y = y * TILE_SIZE;
			SDL_RenderTexture(renderer, tiletextures[tile], 0, &dst_rect);
		}
	}

	SDL_SetRenderTarget(renderer, previous_target);
	PROGRAM_FLAGS &= ~FLAG_REDRAWLVL;
}
