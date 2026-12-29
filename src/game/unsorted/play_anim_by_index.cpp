/* armcc 5.04 b82 matched TU. */
/* FUN_00195d60 (0x195D60): plays one of the animations at +0x170 on the player at +0x180. FUN_005f51e8 (0x5F51E8):
 * plays one of the animations at +0x1C8 on that index's player at +0x1A0. Written from the game's code. */
#include "global.h"

typedef struct Unk195D60 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ UiAnim* anims[4];
    /* 0x180 */ UiAnimPlayer* player;
} Unk195D60;

typedef struct Unk5F51E8 {
    /* 0x000 */ char unk_000[0x1A0];
    /* 0x1A0 */ UiAnimPlayer* players[10];
    /* 0x1C8 */ UiAnim* anims[10];
} Unk5F51E8;

extern "C" {

void FUN_00195d60(Unk195D60* self, s32 index) {
    UiAnimPlayer_Play(self->player, self->anims[index], 0, 0.0f);
}

void FUN_005f51e8(Unk5F51E8* self, s32 index) {
    UiAnimPlayer_Play(self->players[index], self->anims[index], 0, 0.0f);
}
}
