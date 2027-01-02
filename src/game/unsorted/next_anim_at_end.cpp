/* armcc 5.04 b82 matched TU. */
/* FUN_003222d0 (0x3222D0), where mm's En_Gk has func_80B521E8: starts the next animation once this one ends. Written
 * from the game's code. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

void FUN_003222d0(EnGk* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, FUN_00240c08(&self->skelAnime, D_0067746C[self->animIndex].animation),
                     2.0f / 3.0f)) {
        self->animIndex = 1;
        FUN_00503698(&self->skelAnime, D_0067746C, 1);
        self->actionFunc = (EnGkActionFunc)FUN_0035930c;
    }
}
}
