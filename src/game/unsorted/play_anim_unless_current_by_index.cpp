/* armcc 5.04 b82. FUN_005f59f0 is NON_MATCHING: see the comment on it. */
/* FUN_005f59f0 (0x5F59F0): plays one of the animations at +0x218 on the player at +0x1B4, unless it is that one
 * already. Written from the game's code. */
#include "global.h"

typedef struct Unk5F59F0 {
    /* 0x000 */ char unk_0[0x1B4];
    /* 0x1B4 */ UiAnimPlayer* player;
    /* 0x1B8 */ char unk_1B8[0x60];
    /* 0x218 */ UiAnim* anims[4];
} Unk5F59F0;

extern "C" {

#ifdef NON_MATCHING
// About 7 words off. It matches with the test and the call in a helper that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void FUN_005f59f0(Unk5F59F0* self, s32 index) {
    if (self->player->anim != self->anims[index]) {
        UiAnimPlayer_Play(self->player, self->anims[index], 1, 0.0f);
    }
}
#endif
}
