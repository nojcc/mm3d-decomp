/* armcc 5.04 b82 matched TU. */
/* FUN_005ec924 (0x5EC924): the index of a name in the table at 0x6309FC, 0 when it is not there. Written from the
 * game's code. */
#include "unk_630898.h"

typedef struct Unk5EC924Names {
    /* 0x0 */ u16 values[5];
} Unk5EC924Names;

extern "C" {

s32 FUN_005ec924(u32 name) {
    Unk630898Halves6 names = D_00630898.unk_164;

    if (names.values[0] == name) {
        return 0;
    }
    if (names.values[1] == name) {
        return 1;
    }
    if (names.values[2] == name) {
        return 2;
    }
    if (names.values[3] == name) {
        return 3;
    }
    if (names.values[4] == name) {
        return 4;
    }
    return 0;
}
}
