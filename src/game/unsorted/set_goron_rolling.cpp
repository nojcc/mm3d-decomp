/* armcc 5.04 b82 matched TU. */
/* FUN_00592398 (0x592398): sets the actor up to roll, with its scale and its talk offer. Written from the game's code.
 */
#include "global.h"

typedef struct Unk592398 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC1C];
    /* 0xE14 */ u16 flags;
    /* 0xE16 */ char unk_E16[0xA];
    /* 0xE20 */ f32 a;
    /* 0xE24 */ f32 b;
    /* 0xE28 */ f32 scale;
    /* 0xE2C */ char unk_E2C[0x12];
    /* 0xE3E */ s16 c;
    /* 0xE40 */ s16 d;
    /* 0xE42 */ char unk_E42[0x2A];
    /* 0xE6C */ s32 e;
} Unk592398;

extern "C" {

void FUN_00592398(Unk592398* self, PlayState* play) {
    FUN_00299b94(self, play, 5);
    Actor_SetScale(&self->actor, self->scale);
    self->actor.gravity = -1.0f;
    self->flags = 0;
    SubS_SetOfferMode(&self->flags, 3, 7);
    self->flags |= 0x60;
    self->e = 0;
    self->c = 0;
    self->d = 0;
    self->a = 0.0f;
    self->b = 0.0f;
}
}
