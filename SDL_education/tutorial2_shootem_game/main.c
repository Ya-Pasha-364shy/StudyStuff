#include "init.h"
#include "draw.h"
#include "defs.h"
#include "input.h"

#include "stage.h"

#include <SDL2/SDL_image.h>

/**
 * @brief
 * Функция выполняет некоторые причудливые математические вычисления для
 * попытки точной блокировки 60 кадров в секунду.
 *
 * Это работает путем проверки того, сколько времени потребовалось для
 * рендеринга предыдущего кадра, и соответствующей настройки значения SDL_Delay.
 * Остаток вступает в игру благодаря 1000/60 = 16,66667.
 * Это аккумулятор, который поможет нам приблизиться к 60 кадрам в секунду,
 * а не к 62 кадрам в секунду. По большей части это работает хорошо.
 */
static void capFrameRate(long *then, float *remainder)
{
    long wait, frameTime;

    wait = 16 + *remainder;

    *remainder -= (int)*remainder;

    frameTime = SDL_GetTicks() - *then;

    wait -= frameTime;

    if (wait < 1)
    {
        wait = 1;
    }

    SDL_Delay(wait);

    *remainder += 0.667;

    *then = SDL_GetTicks();
}

int main(void)
{
    int return_code = 0;

    App app;
    App *app_p = &app;
    memset(app_p, 0, sizeof(App));

    long then;
    float remainder = 0;

    Stage stage = { 0 };
    Entity player = { 0 };

    initSDL(app_p);

    then = SDL_GetTicks();

    initStage(app_p, &player, &stage);

    // игра
    while (1)
    {
        prepareScene(app_p);
        if (!doInput(app_p)) {
            break;
        }

        app_p->logic_and_draw.logic(app_p, &player, &stage);
        app_p->logic_and_draw.draw(app_p, &stage);

        presentScene(app_p);
        capFrameRate(&then, &remainder);
    }

    // освобождаем всю память под пули, которые есть на карте
    for (Entity *current_bullet = stage.bulletHead.next;
         current_bullet != NULL;)
    {
        Entity *to_free = current_bullet;
        current_bullet = current_bullet->next;
        free(to_free);
    }

    // освобождаем память под всех игроков, которые есть на карте
    for (Entity *current_fighter = stage.fighterHead.next;
         current_fighter != NULL;)
    {
        Entity *to_free = current_fighter;
        current_fighter = current_fighter->next;
        if (to_free == &player) {
            continue;
        }
        free(to_free);
    }
    killSDL(app_p);

    return return_code;
}