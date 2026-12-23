/* armcc 5.04 b82 matched TU. */
/* FUN_005c6f90 (0x5C6F90): converts a float to 16 bits. Written from the game's code. */
#include "global.h"

extern "C" {

u16 FUN_005c6f90(f32 value) {
    u32 bits = *(u32*)&value;
    s32 exponent = bits & 0x7FFFFFFF;

    if (exponent != 0) {
        exponent = ((bits >> 23) & 0xFF) - 112;
        if (exponent < 0) {
            return (bits >> 31) << 15;
        }
    }
    return ((bits >> 31) << 15) | (((bits << 9) >> 22) | (exponent << 10));
}
}
