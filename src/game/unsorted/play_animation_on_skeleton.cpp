/* armcc 5.04 b82 matched TU. */
/* FUN_004b9d20 (0x4B9D20, mm's EnOwl_ChangeMode): sets the owl's action and plays an animation once on the skeleton it
 * makes the active one. Written from the game's code. */
#include "game/actors/En_Owl/z_en_owl.h"

extern "C" {

void FUN_004b9d20(EnOwl* self, EnOwlActionFunc actionFunc, EnOwlFunc unkFunc, SkelAnime* skelAnime,
                  struct AnimationHeader* animation, f32 morphFrames) {
    self->curSkelAnime = skelAnime;
    FUN_0046bf8c(self->curSkelAnime, animation, 1.0f, 0.0f, FUN_00240c08(self->curSkelAnime, animation), 2,
                 morphFrames);
    self->actionFunc = actionFunc;
    self->unk_414 = unkFunc;
}
}
