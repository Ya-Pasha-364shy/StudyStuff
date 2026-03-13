#ifndef _DEFS_HEADER_
#define _DEFS_HEADER_

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define MAX_KEYBOARD_KEYS   350

#define PLAYER_SPEED        5
#define PLAYER_BULLET_SPEED 16

#define PLAYER_SIDE 0
#define ENEMY_SIDE 1

#define FPS 60
#define ALIEN_BULLET_SPEED 8

#define MAX(a, b) \
    ({ \
        __typeof__ (a) _a = (a); \
        __typeof__ (b) _b = (b); \
        _a > _b ? _a : _b; \
    })

#define MIN(a, b) \
    ({ \
        __typeof__ (a) _a = (a); \
        __typeof__ (b) _b = (b); \
        _a < _b ? _a : _b; \
    })

#include <stdbool.h>

#endif