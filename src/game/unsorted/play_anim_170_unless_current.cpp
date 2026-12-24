/* armcc 5.04 b82 matched TU. */
/* FUN_005f325c (0x5F325C): plays the animation at +0x174 on the player at +0x170, unless it is that one already.
 * Written from the game's code. */
#include "global.h"
#include "unk_5f325c.h"

extern "C" {

static inline void PlayAnim(Unk5F5204Anims* self, s32 index) {
    if (self->player->anim != self->anims[index]) {
        UiAnimPlayer_Play(self->player, self->anims[index], 0, 0.0f);
    }
}

void FUN_005f325c(Unk5F325C* self) {
    PlayAnim(&self->unk_170, 0);
}
}
