/* armcc 5.04 b82 matched TU. */
/* FUN_005f0a7c (0x5F0A7C): moves to a new state, with its animation when the last one asked for it. Written from the
 * game's code. */
#include "global.h"
#include "z3Dlayout.h"

struct Unk5F0A7C {
    /* 0x000 */ char unk_000[0x230];
    /* 0x230 */ UiAnimPlayer* player;
    /* 0x234 */ char unk_234[0x4C];
    /* 0x280 */ UiAnim* unk_280;
    /* 0x284 */ UiAnim* unk_284;
    /* 0x288 */ char unk_288[0x39];
    /* 0x2C1 */ u8 state;
    /* 0x2C2 */ u16 unk_2C2;
    /* 0x2C4 */ char unk_2C4[0xC];
    /* 0x2D0 */ s32 unk_2D0;
}; // size = 0x2D4

extern "C" {

void FUN_005f0a7c(Unk5F0A7C* self, s32 state) {
    switch (state) {
        case 0:
            if (self->unk_2C2 == 0xFFFF) {
                return;
            }
            if ((self->player->anim != self->unk_284) && (self->state == 2)) {
                UiAnimPlayer_Play(self->player, self->unk_284, 0, 0.0f);
            }
            break;
        case 1:
            if ((self->player->anim != self->unk_284) && (self->state == 2)) {
                UiAnimPlayer_Play(self->player, self->unk_284, 0, 0.0f);
            }
            break;
        case 2:
            if (self->unk_2D0 < 2) {
                return;
            }
            if (self->player->anim != self->unk_280) {
                UiAnimPlayer_Play(self->player, self->unk_280, 0, 0.0f);
            }
            break;
    }
    self->state = state;
}
}
