/* armcc 5.04 b82 matched TU. */
/* FUN_004f7a70 (0x4F7A70): starts an animation at two thirds of its speed and clears the byte at +0x3BD.
 * FUN_00503484 (0x503484): starts an animation at two thirds of its speed and clears the byte at +0x3BD. Written
 * from the game's code. */
#include "global.h"

extern "C" {

void FUN_004f7a70(PlayState* play, Player* self, s32 animIndex) {
    FUN_00228fcc(&self->skelAnime, play, animIndex, 2.0f / 3.0f);
    self->skelAnime.unk_89 = 0;
}

void FUN_00503484(PlayState* play, Player* self, s32 animIndex) {
    FUN_00219ac4(&self->skelAnime, play, animIndex, 2.0f / 3.0f);
    self->skelAnime.unk_89 = 0;
}
}
