#ifndef _UTILITIES_HEADER_
#define _UTILITIES_HEADER_

#include "defs.h"

#include <stdlib.h>

/**
 * @brief
 * Функция вычисляет факт пересечения на основании
 * уравнений граней прямоугольников пули и вражеского космического корабля.
 * @returns
 * `true` пересечение обнаружено, этот космический корабль должен быть разрушен
 * Побочный эффект - удаление снаряда нашего космического корабля, который поразил врага.
 * @returns
 * `false` пересечение не обнаружено, никого не удаляем.
 */
bool isCollision(int x1, int y1, int w1, int h1,
                 int x2, int y2, int w2, int h2);

/**
 * @brief
 * Функция, корректирующая движение снарядов ботов в сторону игрока
 */
void calcSlope(int x1, int y1, int x2, int y2,
               float *dx, float *dy);

#endif