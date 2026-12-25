/* armcc 5.04 b82 matched TU. */
/* FUN_001b6b2c (0x1B6B2C): shows a frame of the animation at +0x17C on the player at +0x174. FUN_001d74f4 (0x1D74F4):
 * takes the animations off the players at +0x170, +0x174 and +0x178. Written from the game's code; no assert string
 * names the file. */
#include "global.h"

typedef struct Unk1B6B2C {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ UiAnimPlayer* player;
    /* 0x178 */ char unk_178[0x4];
    /* 0x17C */ void* anim;
} Unk1B6B2C;

typedef struct Unk1D74F4 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ UiAnimPlayer* unk_170;
    /* 0x174 */ UiAnimPlayer* unk_174;
    /* 0x178 */ UiAnimPlayer* unk_178;
} Unk1D74F4;

extern "C" {

void FUN_001b6b2c(Unk1B6B2C* self, s32 frame) {
    FUN_00191e88(self->player, self->anim, frame);
}

void FUN_001d74f4(Unk1D74F4* self) {
    FUN_00191e88(self->unk_170, NULL, 0.0f);
    FUN_00191e88(self->unk_178, NULL, 0.0f);
    FUN_00191e88(self->unk_174, NULL, 0.0f);
}
}
