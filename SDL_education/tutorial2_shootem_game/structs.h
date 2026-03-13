#ifndef _STRUCTS_HEADER_
#define _STRUCTS_HEADER_

#include "defs.h"

#include <SDL2/SDL.h>

typedef struct App App;

typedef struct Entity {
    float x;
    float y;

    int w;
    int h;

    float dx;
    float dy;

    int health;
    int reload;

    // для определения принадлежности к тому или иному активному элементу
    bool side;

    SDL_Texture *texture;

    // для большого количества игроков или их пуль
    struct Entity *next;
} Entity;

typedef struct Stage {
    Entity fighterHead, *fighterTail;
    Entity bulletHead, *bulletTail;
} Stage;

typedef struct Delegate {
    void (*logic)(App *, Entity *, Stage *);
    void (*draw)(App *, Stage *);
} Delegate;

typedef struct App {
    SDL_Window *window;
    SDL_Renderer *renderer;

    // методы приложения - логика + отрисовка на экран через рендеринг
    Delegate logic_and_draw;

    // для обнаружения нажатий клавиш и огня
    int keyboard[MAX_KEYBOARD_KEYS];
} App;

#endif