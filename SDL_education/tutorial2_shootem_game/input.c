#include "input.h"

#include <SDL2/SDL.h>

bool doKeyUp(App *app, SDL_KeyboardEvent *event)
{
    if (event->repeat == 0 && event->keysym.scancode < MAX_KEYBOARD_KEYS)
    {
        app->keyboard[event->keysym.scancode] = 0;
    }

    if (event->keysym.scancode == SDL_SCANCODE_ESCAPE)
    {
        return false;
    }
    return true;
}

void doKeyDown(App *app, SDL_KeyboardEvent *event)
{
    if (event->repeat == 0 && event->keysym.scancode < MAX_KEYBOARD_KEYS)
    {
        app->keyboard[event->keysym.scancode] = 1;
    }
}

bool doInput(App *app)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                return false;

            case SDL_KEYDOWN:
                doKeyDown(app, &event.key);
                break;

            case SDL_KEYUP:
                return doKeyUp(app, &event.key);

            default:
                break;
        }
    }

    return true;
}