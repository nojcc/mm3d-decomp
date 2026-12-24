/* armcc 5.04 b82 matched TU. */
/* FUN_00334d28 (0x334D28): waits for the animation's end, then plays the one its flag asks for. Written from the game's
 * code. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void FUN_00334d28(EnKnight* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 1.0f / 1.5f)) {
        s32 animation = 99;
        if (self->unk_10C4 != 0) {
            animation = 44;
        }
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)animation, 0.0f);
        self->actionFunc = FUN_002f77e4;
    }
}
}
