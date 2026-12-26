/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d3bd8 (0x5D3BD8): the value at x on the line through (x0, y0) and (x1, y1), or the middle of y0 and y1 when x0
 * and x1 are the same. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_005d3bd8(f32 x, f32 x0, f32 x1, f32 y0, f32 y1) {
    if (x0 == x1) {
        return 0.5f * (y0 + y1);
    }

    f32 dx = x0 - x1;

    return (y0 - y1) * x / dx + (x0 * y1 - x1 * y0) / dx;
}
}
