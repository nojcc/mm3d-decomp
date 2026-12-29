/* armcc 5.04 b82 matched TU. */
/* FUN_001cfa3c (0x1CFA3C): plays the animation at +0xBC on the player at +0xB4 unless it plays or the byte at +0x1EB is
 * set. Written from the game's code. */
#include "global.h"

typedef struct Unk1CFA3C {
    /* 0x000 */ char unk_0[0xB4];
    /* 0x0B4 */ UiAnimPlayer* player;
    /* 0x0B8 */ char unk_B8[0x4];
    /* 0x0BC */ UiAnim* anim;
    /* 0x0C0 */ char unk_C0[0x12B];
    /* 0x1EB */ bool unk_1EB;
} Unk1CFA3C;

extern "C" {

void FUN_001cfa3c(Unk1CFA3C* self) {
    if (!self->unk_1EB && !self->player->playing) {
        UiAnimPlayer_Play(self->player, self->anim, 1, 0.0f);
    }
}
}
