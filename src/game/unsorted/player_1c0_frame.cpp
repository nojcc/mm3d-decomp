/* armcc 5.04 b82 matched TU. */
/* FUN_0061232c (0x61232C): whether the player at +0x1C0 exists and is past frame 0. FUN_006030a0 (0x6030A0): sets
 * the frame of the player at +0x1C0, if it has one. Written from the game's code. */
#include "global.h"

typedef struct Unk61232C {
    /* 0x000 */ char unk_0[0x1C0];
    /* 0x1C0 */ UiAnimPlayer* player;
} Unk61232C;

extern "C" {

bool FUN_0061232c(Unk61232C* self) {
    return self->player != NULL && self->player->frame > 0.0f;
}

void FUN_006030a0(Unk61232C* self, u32 frame) {
    if (self->player != NULL) {
        UiAnimPlayer_SetFrame(self->player, frame);
    }
}
}
