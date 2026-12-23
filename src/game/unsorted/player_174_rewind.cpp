/* armcc 5.04 b82 matched TU. */
/* FUN_005f9bd8 (0x5F9BD8): rewinds the player at +0x174 once it has stopped. Written from the game's code. */
#include "global.h"

typedef struct Unk5F9BD8 {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ UiAnimPlayer* player;
} Unk5F9BD8;

extern "C" {

void FUN_005f9bd8(Unk5F9BD8* self) {
    if (!self->player->playing) {
        FUN_001c1184((struct Unk1C1184*)self->player);
        UiAnimPlayer_SetFrame(self->player, 0.0f);
    }
}
}
