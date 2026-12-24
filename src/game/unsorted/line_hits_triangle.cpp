/* armcc 5.04 b82 matched TU. */
/* FUN_004f8a10 (0x4F8A10): whether the line hits the triangle at +0x40, while it is on. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk4F8A10 {
    /* 0x00 */ char unk_00[0x2F];
    /* 0x2F */ u8 flags;
    /* 0x30 */ char unk_30[0x10];
    /* 0x40 */ char tri[4];
} Unk4F8A10;

extern "C" {

s32 FUN_004f8a10(void* a, void* b, Unk4F8A10* self, Vec3f* from, Vec3f* to) {
    Vec3f hit1;
    Vec3f hit2;

    if (!(self->flags & 1)) {
        return 0;
    }
    return FUN_00435cac(self->tri, from, to, &hit1, &hit2) != 0;
}
}
