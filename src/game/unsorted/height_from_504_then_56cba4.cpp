/* armcc 5.04 b82 matched TU. */
/* FUN_0030b8ec (0x30B8EC): goes to the height at +0x504, clears the speed and sets the function at +0x4EC to 0x56CBA4.
 * Written from the game's code. */
#include "global.h"

typedef void (*Unk30B8ECFunc)(struct Unk30B8EC*, PlayState*);

typedef struct Unk30B8EC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2F4];
    /* 0x4EC */ Unk30B8ECFunc actionFunc;
    /* 0x4F0 */ char unk_4F0[0x14];
    /* 0x504 */ f32 unk_504;
} Unk30B8EC;

extern "C" {

void FUN_0030b8ec(Actor* thisx) {
    Unk30B8EC* self = (Unk30B8EC*)thisx;

    CopyF32(&thisx->world.pos.y, &self->unk_504);
    thisx->speed = 0.0f;
    self->actionFunc = FUN_0056cba4;
}
}
