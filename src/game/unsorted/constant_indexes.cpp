/* armcc 5.04 b82 matched TU. */
/* FUN_00141c00 (0x141C00): the index of a texture unit's name (0x84C0 to 0x84C3), 0 when it is none of them.
 * FUN_00141c44 (0x141C44): the index of a combiner constant's name (0x62C0 to 0x62C3), 0 when it is none of them.
 * FUN_00157bc8 (0x157BC8): the index of a name from 0x62A0 to 0x62A5, 0 when it is none of them. Written from the
 * game's code. */
#include "global.h"

extern "C" {

s32 FUN_00141c00(u32 name) {
    if (name == 0x84C0) {
        return 0;
    }
    if (name == 0x84C1) {
        return 1;
    }
    if (name == 0x84C2) {
        return 2;
    }
    if (name == 0x84C3) {
        return 3;
    }
    return 0;
}

s32 FUN_00141c44(u32 name) {
    if (name == 0x62C0) {
        return 0;
    }
    if (name == 0x62C1) {
        return 1;
    }
    if (name == 0x62C2) {
        return 2;
    }
    if (name == 0x62C3) {
        return 3;
    }
    return 0;
}

s32 FUN_00157bc8(u32 name) {
    if (name == 0x62A0) {
        return 0;
    }
    if (name == 0x62A1) {
        return 1;
    }
    if (name == 0x62A2) {
        return 2;
    }
    if (name == 0x62A3) {
        return 3;
    }
    if (name == 0x62A4) {
        return 4;
    }
    if (name == 0x62A5) {
        return 5;
    }
    return 0;
}
}
