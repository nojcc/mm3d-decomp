/* armcc 5.04 b82 matched TU. */
/* FUN_0045cd6c (0x45CD6C): starts the animation 6 when the last one ends, once. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Po_Composer/z_en_po_composer.h"

extern "C" {

s32 FUN_0045cd6c(EnPoComposer* self) {
    if (self->unk_A9A == 0 && FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        self->unk_A9A++;
        FUN_004e39d8(&self->skelAnime, sEnPoComposerAnimationInfo, 6);
    }
}
}
