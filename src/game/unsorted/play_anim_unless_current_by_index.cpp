/* armcc 5.04 b82 matched TU. */
/* FUN_005f59f0 (0x5F59F0): plays one of the animations at +0x218 on the player at +0x1B4, unless it is that one
 * already. Written from the game's code. */
#include "global.h"

typedef struct Unk5F59F0 {
    /* 0x000 */ char unk_0[0x1B4];
    /* 0x1B4 */ UiAnimPlayer* player;
    /* 0x1B8 */ char unk_1B8[0x60];
    /* 0x218 */ void* anims[4];
} Unk5F59F0;

extern "C" {

static inline void PlayAnim(UiAnimPlayer* player, void* anim, s32 mode, f32 frame) {
    if (player->anim != anim) {
        UiAnimPlayer_Play(player, anim, mode, frame);
    }
}

void FUN_005f59f0(Unk5F59F0* self, s32 index) {
    PlayAnim(self->player, self->anims[index], 1, 0.0f);
}
}
