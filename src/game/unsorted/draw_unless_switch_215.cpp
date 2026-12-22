/* armcc 5.04 b82 matched TU. */
/* FUN_003eb5ec (0x3EB5EC): sets the draw function to FUN_004951a0, or to none when the switch flag at +0x215 is set.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk3EB5EC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1D];
    /* 0x215 */ u8 switchFlag;
} Unk3EB5EC;

extern "C" {

void FUN_004951a0(Actor* thisx, PlayState* play); // 0x4951A0

void FUN_003eb5ec(Unk3EB5EC* self, PlayState* play) {
    if (Flags_GetSwitch(play, self->switchFlag)) {
        self->actor.draw = NULL;
    } else {
        self->actor.draw = FUN_004951a0;
    }
}
}
