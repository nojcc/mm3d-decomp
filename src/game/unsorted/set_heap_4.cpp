/* armcc 5.04 b82 matched TU. */
/* FUN_001453fc (0x1453FC): keeps the heap at +4 and returns 1. Written from the game's code. */
#include "global.h"

struct Unk1453FC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* heap;
};

extern "C" {

s32 FUN_001453fc(Unk1453FC* self, void* heap) {
    self->heap = heap;
    return 1;
}
}
