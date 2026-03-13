#ifndef _DRAW_HEADER_
#define _DRAW_HEADER_

#include "structs.h"

void presentScene(App *app);
void prepareScene(App *app);

SDL_Texture *loadTexture(char *filename, App *app);
void blit(SDL_Texture *texture, App *app, int x, int y, int h, int w);

#endif