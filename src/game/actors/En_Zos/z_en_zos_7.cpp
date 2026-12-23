/* armcc 5.04 b82 matched TU. */
/* FUN_0051986c (0x51986C): goes on to its next state after the event, else plays one of its two animations. Written
 * from the game's code. */
#include "global.h"
#include "game/actors/En_Zos/z_en_zos.h"

static inline void EnZos_PlayNextAnim(EnZos* self) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (Rand_ZeroFloat(1.0f) < 0.9f) {
            EnZos_ChangeAnim(self, 0, 2, false, 0.0f);
        } else {
            EnZos_ChangeAnim(self, 1, 2, false, 0.0f);
        }
    }
}

extern "C" {

void FUN_0051986c(EnZos* self, PlayState* play) {
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(79, 0x01))) {
        self->actionFunc = FUN_003306a0;
        EnZos_ChangeAnim(self, 7, 2, true, -5.0f);
        return;
    }
    EnZos_PlayNextAnim(self);
}
}
