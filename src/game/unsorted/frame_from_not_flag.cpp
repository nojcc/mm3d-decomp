/* armcc 5.04 b82 matched TU. */
/* FUN_005f5bf0 (0x5F5BF0): sets the frame of the player at +0x1C0 to 0 or 1. Written from the game's code. */
#include "global.h"

typedef struct Unk5F5BF0 {
    /* 0x000 */ char unk_0[0x1C0];
    /* 0x1C0 */ UiAnimPlayer* player;
} Unk5F5BF0;

extern "C" {

void FUN_005f5bf0(Unk5F5BF0* self, bool on) {
    UiAnimPlayer_SetFrame(self->player, on ^ 1);
}
}
