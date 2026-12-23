/* armcc 5.04 b82 matched TU. */
/* FUN_002c7004 (0x2C7004): changes its animation when it ends, and after 120 frames uncovers its eye and starts
 * FUN_00443fdc. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

void FUN_002c7004(EnEgol* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (self->animIndex == 9) {
        if (self->animEndFrame <= curFrame) {
            EnEgol_ChangeAnim(self, 15);
        } else {
            return;
        }
    }
    self->actionTimer++;
    if (self->actionTimer > 120) {
        self->eyeCollider.elements[0].base.elemMaterial = 2;
        self->bodyCollider.elements[0].dim.modelSphere.radius = 20.0f;
        self->bodyCollider.elements[1].dim.modelSphere.radius = 20.0f;
        EnEgol_ChangeAnim(self, 10);
        self->action = 9;
        self->actionFunc = FUN_00443fdc;
    }
}
}
