#include <SDL3/SDL.h>

#ifndef __VISUAL_H__
#define __VISUAL_H__

extern SDL_Texture *level_texture;

/**
 * Load an Image as SDL_Surface
 *
 * \param filepath File path to the image file
 */
SDL_Surface* LoadImage(const char *filepath);

/**
 * Render ASCII text on the screen
 *
 * \param renderer Renderer
 * \param x Screen X position
 * \param y Screen Y position
 * \param text Text to render
 * \param r Red color value
 * \param g Greeen color value
 * \param b Blue color value
 */
void RenderText(SDL_Renderer *renderer, float x, float y, const char *text, float r, float g, float b);

/**
 * Render the level field
 *
 * \param Renderer
 */
void RenderLevelTexture(SDL_Renderer *renderer);

#endif
