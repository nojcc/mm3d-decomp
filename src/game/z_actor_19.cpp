/* armcc 5.04 b82 matched TU. */
/* func_800BC620, which mm uses to draw a shadow and MM3D leaves empty: the linker puts a NOP in place of every call
 * (symbols/removed.csv). */
#include "global.h"

extern "C" {

void func_800BC620(Vec3f* pos, Vec3f* scale, u8 alpha, PlayState* play) {
}
}
