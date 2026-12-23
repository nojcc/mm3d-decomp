/* armcc 5.04 b82 matched TU. */
/* FUN_004f54b0 (0x4F54B0): as mm's EnInvisibleRuppe_Update: runs its action and updates its collider. Written from the
 * game's code. */
#include "game/actors/En_Invisible_Ruppe/z_en_invisible_ruppe.h"

extern "C" {

void FUN_004f54b0(Actor* thisx, PlayState* play2) {
    EnInvisibleRuppe* self = (EnInvisibleRuppe*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 32.0f, 30.0f, 0.0f, 4);
}
}
