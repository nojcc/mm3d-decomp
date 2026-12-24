/* armcc 5.04 b82 matched TU. */
/* FUN_0029835c (0x29835C): unless the week event flag 22_04 is set, sets bit 1 of the halfword at +0x4E4 the
 * first time, and afterwards plays sound 0x1000552 at +0x24. Written from the game's code. */
#include "global.h"

typedef struct Unk29835C {
    /* 0x0 */ char unk_0[0x24];
    /* 0x24 */ Vec3f pos;
    /* 0x30 */ char unk_30[0x4B4];
    /* 0x4E4 */ u16 flags;
} Unk29835C;

extern "C" {

void FUN_00486f04(Vec3f* pos, u32 sfxId); // 0x486F04

void FUN_0029835c(Unk29835C* self) {
    if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(22, 0x04))) {
        if (!(self->flags & 2)) {
            self->flags |= 2;
        } else {
            FUN_00486f04(&self->pos, 0x1000552);
        }
    }
}
}
