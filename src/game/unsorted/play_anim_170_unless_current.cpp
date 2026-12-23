/* armcc 5.04 b82 matched TU. */
/* FUN_005f325c (0x5F325C): plays the animation at +0x174 on the player at +0x170, unless it is that one already.
 * Written from the game's code. */
#include "global.h"

// A player and the animations it plays.
typedef struct Unk5F325CAnims {
    /* 0x0 */ UiAnimPlayer* player;
    /* 0x4 */ void* anims[1]; // as many as the layout has
} Unk5F325CAnims;

typedef struct Unk5F325C {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk5F325CAnims unk_170;
} Unk5F325C;

extern "C" {

static inline void PlayAnim(Unk5F325CAnims* self, s32 index) {
    if (self->player->anim != self->anims[index]) {
        UiAnimPlayer_Play(self->player, self->anims[index], 0, 0.0f);
    }
}

void FUN_005f325c(Unk5F325C* self) {
    PlayAnim(&self->unk_170, 0);
}
}
