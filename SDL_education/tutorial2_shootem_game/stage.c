#include "stage.h"
#include "draw.h"
#include "util.h"

#include <stdbool.h>

static SDL_Texture *enemyTexture = NULL;
static SDL_Texture *bulletTexture = NULL;
static SDL_Texture *enemyBulletTexture = NULL;

int enemySpawnTimer = 0;

static void resetStage(bool is_first_call, Stage *stage, Entity *player, App *app);

/**
 * @brief
 * Функция обходит всех юнитов на карте,
 * анализируя есть ли пересечение между снарядом `bullet` и рассматриваемом юнитом.
 *
 * Если пересечение обнаружено, переводит здоровье пули на 0, а здоровье юнита на 0,
 * на следующем этапе логической обработки этот юнит будет удалён.
 */
static bool bulletHitFighter(Entity *bullet, Stage *stage)
{
    for (Entity *current_fighter = stage->fighterHead.next;
         current_fighter != NULL;
         current_fighter = current_fighter->next)
    {
        if (current_fighter->side != bullet->side &&
            isCollision(bullet->x, bullet->y, bullet->w, bullet->h,
                        current_fighter->x, current_fighter->y,
                        current_fighter->w, current_fighter->h))
        {
            // изменение здоровья пули на 0 пока что нигде дальше не используется.
            bullet->health = 0;
            current_fighter->health = 0;

            return true;
        }
    }

    return false;
}

/**
 * @brief
 * Функция проходит по связанному списку снарядов игроков
 * и увеличивает координаты по x и y на значения dx и dy соотв.
 * Функция удаляет те снаряды, что вышли за пределы игрового окна.
 */
static void doBullets(Stage *stage)
{
    fprintf(stderr, "! doBullets !\n");

    Entity *previous_bullet = &stage->bulletHead;

    for (Entity *current_bullet = stage->bulletHead.next;
         current_bullet != NULL;
         current_bullet = current_bullet->next)
    {
        current_bullet->x += current_bullet->dx;
        current_bullet->y += current_bullet->dy;

        if (current_bullet->x > SCREEN_WIDTH || current_bullet->y > SCREEN_HEIGHT ||
            current_bullet->x < -current_bullet->w || current_bullet->y < -current_bullet->h ||
            bulletHitFighter(current_bullet, stage))
        {
            if (current_bullet == stage->bulletTail)
            {
                stage->bulletTail = previous_bullet;
            }

            previous_bullet->next = current_bullet->next;
            free(current_bullet);
            current_bullet = previous_bullet;
        }

        previous_bullet = current_bullet;
    }

    fprintf(stderr, "! doBullets: ok !\n");
}

/**
 * @brief
 * Функция просматривает значения массива по некоторым индексам.
 * Если было найдено положительное значение, то реагируем на него соотв. образом,
 * описанном в телах условных блоков if
 */
static void doPlayer(App *app, Entity *player, Stage *stage)
{
    fprintf(stderr, "! doPlayer !\n");

    player->dx = player->dy = 0;

    // за 8 вызовов этой функции, то есть за 8 кадров, перезарядка должна пройти
    if (player->reload > 0)
    {
        player->reload--;
    }

    if (app->keyboard[SDL_SCANCODE_UP])
    {
        player->dy = -PLAYER_SPEED;
    }

    if (app->keyboard[SDL_SCANCODE_DOWN])
    {
        player->dy = PLAYER_SPEED;
    }

    if (app->keyboard[SDL_SCANCODE_LEFT])
    {
        player->dx = -PLAYER_SPEED;
    }

    if (app->keyboard[SDL_SCANCODE_RIGHT])
    {
        player->dx = PLAYER_SPEED;
    }

    if ((app->keyboard[SDL_SCANCODE_LCTRL] || app->keyboard[SDL_SCANCODE_SPACE]) &&
        player->reload == 0)
    {
        /**
         * Создание снаряда и добавление его в связанный список
         */
        Entity *bullet = calloc(1, sizeof(Entity));

        stage->bulletTail->next = bullet;
        stage->bulletTail = bullet;

        bullet->x = player->x + 80;
        bullet->y = player->y;

        bullet->dx = PLAYER_BULLET_SPEED;
        bullet->dy = 0;

        bullet->health = 1;
        bullet->texture = bulletTexture;

        bullet->side = PLAYER_SIDE;

        SDL_QueryTexture(bullet->texture, NULL, NULL, &bullet->w, &bullet->h);

        bullet->y += (player->h / 2) - bullet->h / 2;

        player->reload = 8;

        player->x += player->dx;
        if (player->x < 0) {
            player->x = 0;
        } else if (player->x > (SCREEN_WIDTH - 120)) {
            player->x = (SCREEN_WIDTH - 120);
        }

        player->y += player->dy;
        if (player->y < 0) {
            player->y = 0;
        } else if (player->y > (SCREEN_HEIGHT - 120)) {
            player->y = (SCREEN_HEIGHT - 120);
        }
    }

    fprintf(stderr, "! doPlayer: ok !\n");
}

static void fireAlienBullet(Entity *enemy, Entity *player, Stage *stage)
{
    Entity *bullet = calloc(1, sizeof(Entity));
    stage->bulletTail->next = bullet;
    stage->bulletTail = bullet;

    bullet->x = enemy->x - 80;
    bullet->y = enemy->y;
    bullet->health = 1;
    bullet->texture = enemyBulletTexture;
    bullet->side = ENEMY_SIDE;

    SDL_QueryTexture(bullet->texture, NULL, NULL, &bullet->w, &bullet->h);

    bullet->x += (enemy->w / 2) - (bullet->w / 2);
    bullet->y += (enemy->h / 2) - (bullet->h / 2);

    calcSlope(player->x + (player->w / 2), player->y + (player->h / 2),
              enemy->x, enemy->y, &bullet->dx, &bullet->dy);

    bullet->dx *= ALIEN_BULLET_SPEED;
    bullet->dy *= ALIEN_BULLET_SPEED;

    enemy->reload = (rand() % FPS * 2);
}

/**
 * @brief
 * Функция выполняет следующие действия:
 * 1) увеличивает значения координат каждого корабля враждуюших сторон
 *    либо в зависимости от заскриптованных действий, либо же от нажатий клавиш игрок(а)/(ов).
 * 2) проверяет, вышел ли вражеский корабль за пределы поля (если да, то он удаляется)
 * 3) проверяет, попал ли наш снаряд во вражеский корабль и если да,
 *    то он удаляется вместе со снарядом
 */
static void doFighters(Entity *player, Stage *stage)
{
    fprintf(stderr, "! doFighters !\n");

    Entity *previous_fighter = &stage->fighterHead;

    for (Entity *current_fighter = stage->fighterHead.next;
         current_fighter != NULL;
         current_fighter = current_fighter->next)
    {
        current_fighter->x += current_fighter->dx;
        current_fighter->y += current_fighter->dy;

        if (current_fighter != player && (current_fighter->x < -current_fighter->w))
        {
            current_fighter->health = 0;
        }
        if (current_fighter->health == 0)
        {
            if (current_fighter == stage->fighterTail)
            {
                stage->fighterTail = previous_fighter;
            }

            previous_fighter->next = current_fighter->next;
            free(current_fighter);
            current_fighter = previous_fighter;
        }

        previous_fighter = current_fighter;
    }

    fprintf(stderr, "! doFighters: ok !\n");
}

static void doEnemies(Stage *stage, Entity *player)
{
    fprintf(stderr, "! doEnemies !\n");

    for (Entity *current_fighter = stage->fighterHead.next;
         current_fighter != NULL;
         current_fighter = current_fighter->next)
    {
        if (current_fighter != player &&
            player != NULL &&
            --current_fighter->reload <= 0)
        {
            fireAlienBullet(current_fighter, player, stage);
        }
    }

    fprintf(stderr, "! doEnemies: ok !\n");
}

/**
 * @brief
 * Функция выполняет следующее действие:
 * если значение счётчика меньше или равно нуля, то
 * мы генериурем один вражеский корабль,
 * занося его в связанный список всех активных космических кораблей.
 *
 * Определяем:
 * 1) первоначальные значения координат и скорости случайно;
 * 2) через сколько вызовов данной функции будет сгенерирован следующий враждебный корабль.
 */
static void spawnEnemies(Stage *stage)
{
    fprintf(stderr, "! spawnEnemies !\n");

    if (--enemySpawnTimer <= 0)
    {
        Entity *enemy = calloc(1, sizeof(Entity));
        if (enemy == NULL) {
            SDL_LogCritical(SDL_LOG_CATEGORY_SYSTEM, "Unable to create entity for enemy of player !");
            return;
        }

        if (stage == NULL) {
            fprintf(stderr, "stage is null !!!!\n");
        }
        if (stage->fighterTail == NULL) {
            fprintf(stderr, "stage->fighterTail is NULL !\n");
        }

        stage->fighterTail->next = enemy;
        stage->fighterTail = enemy;

        fprintf(stderr, "!!! stage checking !!!\n");
        for (Entity *current_fighter = stage->fighterHead.next;
            current_fighter != NULL;
            current_fighter = current_fighter->next)
        {
            fprintf(stderr, "[checking when create enemy] current_fighter = %p\n", current_fighter);
        }

        enemy->x = SCREEN_WIDTH;
        enemy->y = rand() % SCREEN_HEIGHT;
        enemy->texture = enemyTexture;
        enemy->health = 1;
        enemy->side = ENEMY_SIDE;

        enemy->reload = FPS * (1 + (rand() % 3));

        enemy->w = enemy->h = 100;

        // скорость
        enemy->dx = -(2 + (rand() % 2));
        // значение, через которое появится следующий пришелец
        enemySpawnTimer = 240 + (rand() % 60);
    }

    fprintf(stderr, "! spawnEnemies: ok !\n");
}
/**
 * @brief
 * Функция, осуществляющая логику всех взаимодействий активных сущностей на карте,
 * а также переводящая некоторые события нажатия клавиш в изменения по положению игрока на карте.
 */
static void logic(App *app, Entity *player, Stage *stage)
{
    if (player->health != 0)
    {
        fprintf(stderr, "game continue !!!\n");

        // установка значений массива по индексам, соответствующим
        // событиям нажатия на клавишу
        doPlayer(app, player, stage);

        // создание врагов и добавление их в связанный список
        spawnEnemies(stage);

        // создание снарядов врагов и добавление их в связанный список
        doEnemies(stage, player);

        // изменение координат всех игровых сущностей, удаление, если в них попал снаряд на прошлой итерации
        doFighters(player, stage);

        // изменение координат всех снарядов, удаление, если они выходят за пределы карты
        doBullets(stage);
    } else {
        resetStage(false, stage, player, app);
    }
}

static void drawFighters(App *app, Stage *stage)
{
    fprintf(stderr, "! drawFighters !\n");

    for (Entity *current_fighter = stage->fighterHead.next;
         current_fighter != NULL;
         current_fighter = current_fighter->next)
    {
        fprintf(stderr, "current_fighter = %p; texture = %p; app = %p;\n", current_fighter, current_fighter->texture, app);

        blit(current_fighter->texture, app, current_fighter->x,
             current_fighter->y, current_fighter->h, current_fighter->w);
    }

    fprintf(stderr, "! drawFighters: ok !\n");
}

static void drawBullets(App *app, Stage *stage)
{
    fprintf(stderr, "! drawBullets !\n");

    for (Entity *current_bullet = stage->bulletHead.next;
         current_bullet != NULL;
         current_bullet = current_bullet->next)
    {
        blit(current_bullet->texture, app, current_bullet->x,
             current_bullet->y, current_bullet->h, current_bullet->w);
    }

    fprintf(stderr, "! drawBullets: ok !\n");
}

/**
 * @brief
 * Функция, рисующая на карте все космические корабли с их текущим положением,
 * а также их снаряды с тем или иным положнием.
 */
static void draw(App *app, Stage *stage)
{
    fprintf(stderr, "! draw !\n");

    drawFighters(app, stage);

    drawBullets(app, stage);

    fprintf(stderr, "! draw: ok !\n");
}

static void initPlayer(App *app, Entity *player)
{
    player->texture = loadTexture("entity_images/player_ship.png", app);

    player->x = 100;
    player->y = 100;
    player->w = 100;
    player->h = 100;

    player->side = PLAYER_SIDE;
    player->health = 1;
}

void initStage(App *app, Entity *player, Stage *stage)
{
    fprintf(stderr, "initStage callee !\n");

    app->logic_and_draw.logic = logic;
    app->logic_and_draw.draw = draw;

    enemyTexture = loadTexture("entity_images/alien1.png", app);
    bulletTexture = loadTexture("entity_images/player_ship_bullet.png", app);
    enemyBulletTexture = loadTexture("entity_images/enemy_ship_bullet.png", app);

    resetStage(true, stage, player, app);
    fprintf(stderr, "initStage completed !\n");
}

static void resetStage(bool is_first_call, Stage *stage, Entity *player, App *app)
{
    fprintf(stderr, "resetStage calling\n");

    if (is_first_call == false && stage != NULL)
    {
        // освобождаем всю память под пули, которые есть на карте
        for (Entity *current_bullet = stage->bulletHead.next;
            current_bullet != NULL;)
        {
            Entity *to_free = current_bullet;
            current_bullet = current_bullet->next;
            free(to_free);
        }

        // освобождаем память под всех игроков, которые есть на карте
        for (Entity *current_fighter = stage->fighterHead.next;
            current_fighter != NULL;)
        {
            Entity *to_free = current_fighter;
            current_fighter = current_fighter->next;
            if (to_free != player) {
                free(to_free);
            }
        }

        memset(player, 0, sizeof(Entity));
        memset(stage, 0, sizeof(Stage));
    }

    stage->fighterTail = &stage->fighterHead;
    stage->bulletTail = &stage->bulletHead;

    initPlayer(app, player);

    stage->fighterTail->next = player;
    stage->fighterTail = player;

    for (Entity *current_fighter = stage->fighterHead.next;
        current_fighter != NULL; current_fighter = current_fighter->next)
    {
        fprintf(stderr, "[updated] current_fighter = %p\n", current_fighter);
    }

    fprintf(stderr, "resetStage completed\n");
}