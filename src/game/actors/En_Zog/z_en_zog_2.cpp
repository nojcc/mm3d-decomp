/* armcc 5.04 b82 matched TU. */
/* FUN_002acaa8 (0x2ACAA8): stands still, lowers its shadow while it sinks and starts func_80B94A00 at step 5. Written
 * from the game's code. */
#include "game/actors/En_Zog/z_en_zog.h"
#include "game/actors/En_Zog/z_en_zog.h"

extern "C" {

void FUN_002acaa8(EnZog* self, PlayState* play) {
    self->actor.speed = 0.0f;
    if (++self->unk_CEA == 110) {
        Actor_PlaySfx(&self->actor, 0x1000462);
    }
    if (self->animIndex != 0) {
        if (self->actor.shape.yOffset > 0.0f) {
            self->actor.shape.yOffset -= 20.0f;
        }
        self->actor.velocity.y = -1.0f;
        self->actor.terminalVelocity = -1.0f;
    }
    if (self->unk_2FC == 1 && self->unk_302 == 0) {
        self->unk_2FE = 2;
        self->unk_300 = 2;
    }
    if (self->animIndex == 5) {
        self->actionFunc = func_80B94A00;
    }
    func_80B93A48(self, play);
}
}
