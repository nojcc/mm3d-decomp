/* armcc 5.04 b82. */
/* FUN_004f54b0 (0x4F54B0): as mm's EnInvisibleRuppe_Update: runs its action and updates its collider. Written from the
 * game's code. */
#include "game/actors/En_Invisible_Ruppe/z_en_invisible_ruppe.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_004f54b0(Actor* thisx, PlayState* play) {
    EnInvisibleRuppe* self = (EnInvisibleRuppe*)thisx;

    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 32.0f, 30.0f, 0.0f, 4);
}
#endif
}
