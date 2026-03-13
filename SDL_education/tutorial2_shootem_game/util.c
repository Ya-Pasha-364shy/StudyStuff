#include "util.h"

bool isCollision(int x1, int y1, int w1, int h1,
                 int x2, int y2, int w2, int h2)
{
    return (MAX(x1, x2) < MIN(x1 + w1, x2 + w2)) &&
           (MAX(y1, y2) < MIN(y1 + h1, y2 + h2));
}

void calcSlope(int x_src, int y_src, int x_dst, int y_dst,
               float *dx_src, float *dy_src)
{
    int steps = MAX(abs(x_src - x_dst), abs(y_src - y_dst));

    if (steps == 0)
    {
        *dx_src = *dy_src = 0;
        return;
    }

    *dx_src = (x_src - x_dst);
    *dx_src /= steps;

    *dy_src = (y_src - y_dst);
    *dy_src /= steps;
}