/* armcc 5.04 b82 matched TU. */
/* FUN_0032f698 (0x32F698): starts func_80BCB52C when the animation ends. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

void FUN_0032f698(EnScopenuts* self, PlayState* play) {
    FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);
    if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        self->actionFunc = func_80BCB52C;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, 0);
    }
}
}
