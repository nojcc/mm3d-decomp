/* armcc 5.04 b82 matched TU. */
/* FUN_005f2284 (0x5F2284): sets the animation of the player at +0x23C to the one at +0x290 when its second argument is
 * set, else to none. Written from the game's code. */
#include "global.h"

typedef struct Unk5F2284 {
    /* 0x0 */ char unk_0[0x23C];
    /* 0x23C */ UiAnimPlayer* player;
    /* 0x240 */ char unk_240[0x50];
    /* 0x290 */ UiAnim* anim;
} Unk5F2284;

extern "C" {

void FUN_005f2284(Unk5F2284* self, s32 on) {
    if (on) {
        UiAnimPlayer_SetAnim(self->player, self->anim);
    } else {
        UiAnimPlayer_SetAnim(self->player, NULL);
    }
}
}
