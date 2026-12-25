/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Gamelupy/z_en_gamelupy.c: EnGamelupy_Update, the update slot of the
 * actor's profile (0x676398), in its own unit. `this` is `self`. MM3D's leaves out mm's Actor_MoveWithGravity and
 * Actor_UpdateBgCheckInfo. EnGamelupy_UpdateCollision is static here because MM3D inlines it;
 * FUN_002130a4 is mm's CollisionCheck_SetOC. */
#include "game/actors/En_Gamelupy/z_en_gamelupy.h"

extern "C" {

static void EnGamelupy_UpdateCollision(EnGamelupy* self, PlayState* play) {
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void EnGamelupy_Update(Actor* thisx, PlayState* play) {
    EnGamelupy* self = (EnGamelupy*)thisx;

    self->actionFunc(self, play);
    EnGamelupy_UpdateCollision(self, play);
}
#endif
}
