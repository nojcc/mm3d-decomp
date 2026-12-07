/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rz/z_en_rz.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnRz_Update's
 * blink uses MM3D's frame-scaled Rand_S16Offset (FUN_001f7488, same arguments) and tests `eyeIndex >= 3` (cmp #3,
 * where mm's `> 2` gives cmp #2); CollisionCheck_SetOC is FUN_002130a4. */
#include "game/actors/En_Rz/z_en_rz.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: this + 0x800 for shadowPos.y is formed in r1 where the game has r0, as in EnYb_ActorShadowFunc.
// MM3D compares the floor's height above the old position.
void EnRz_ActorShadowFunc(Actor* thisx, Lights* mapper, PlayState* play) {
    Vec3f oldPos;
    EnRz* self = (EnRz*)thisx;

    if (self->animIndex == EN_RZ_ANIM_LINK_DANCE) {
        f32 tempScale = (((27.0f - self->shadowPos.y) + self->actor.world.pos.y) * ((1 / 2.25f) * 0.001f)) + 0.01f;
        self->actor.scale.x = tempScale;
    }
    Math_Vec3f_Copy(&oldPos, &self->actor.world.pos);
    Math_Vec3f_Copy(&self->actor.world.pos, &self->shadowPos);
    func_800B4AEC(play, &self->actor, 50.0f);

    if (self->actor.floorHeight > oldPos.y) {
        self->actor.world.pos.y = self->actor.floorHeight;
    } else {
        self->actor.world.pos.y = oldPos.y;
    }

    ActorShadow_DrawCircle(&self->actor, mapper, play);
    Math_Vec3f_Copy(&self->actor.world.pos, &oldPos);
    self->actor.scale.x = 0.01f;
}
#endif

void EnRz_Update(Actor* thisx, PlayState* play) {
    EnRz* self = (EnRz*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }

    self->eyeIndex = self->blinkTimer;
    if (self->eyeIndex >= 3) {
        self->eyeIndex = 0;
    }
}
}
