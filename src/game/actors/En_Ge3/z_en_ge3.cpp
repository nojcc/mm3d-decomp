/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ge3/z_en_ge3.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's names for two
 * callees: CollisionCheck_SetOC is FUN_002130a4, and Rand_S16Offset is FUN_001f7488, which scales its frame counts
 * by 1.5. EnGe3_UpdateColliderAndMove and EnGe3_Blink are static: MM3D inlines them. */
#include "game/actors/En_Ge3/z_en_ge3.h"

extern "C" {

static void EnGe3_UpdateColliderAndMove(Actor* thisx, PlayState* play) {
    s32 pad;
    EnGe3* self = (EnGe3*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_4);
}

static void EnGe3_Blink(EnGe3* self, PlayState* play) {
    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }

    self->eyeIndex = self->blinkTimer;

    if (self->eyeIndex >= 3) {
        self->eyeIndex = 0;
    }
}

void EnGe3_Update(Actor* thisx, PlayState* play) {
    EnGe3* self = (EnGe3*)thisx;

    EnGe3_UpdateColliderAndMove(&self->actor, play);
    self->actionFunc(self, play);
    EnGe3_Blink(self, play);
}
}
