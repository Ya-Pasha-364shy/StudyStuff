#include "draw.h"
#include "common.h"

#include <SDL2/SDL_image.h>

void prepareScene(App *app)
{
    SDL_SetRenderDrawColor(app->renderer, 96, 128, 255, 255);
    SDL_RenderClear(app->renderer);
}

void presentScene(App *app)
{
    SDL_RenderPresent(app->renderer);
}

/**
 * It's possible to create
 * a texture in SDL by first creating
 * or loading a surface and then converting
 * it into a texture, but
 * this function does all the work for us in one call.
 */
SDL_Texture *loadTexture(char *filename, App *app)
{
    SDL_Texture *texture;

    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INFO, "Loading %s", filename);

    SDL_Surface *buffer = IMG_Load(filename);

    if (buffer == NULL) {
        fprintf(stderr, "Unable to read %s from filesystem: %s\n", filename, strerror(errno));
        return NULL;
    }
    texture = SDL_CreateTextureFromSurface(app->renderer, buffer);

    SDL_FreeSurface(buffer);

    return texture;
}

/**
 * Draw texture by renderer
 */
void blit(SDL_Texture *texture, App *app, int x, int y, int h, int w)
{
    SDL_Rect dest;

    dest.x = x;
    dest.y = y;
    dest.h = h;
    dest.w = w;

    // drawing
    SDL_RenderCopy(app->renderer, texture /* image, that we want to draw */, NULL /* copy the entire texture */, &dest /* where we want to draw our texture */);
}