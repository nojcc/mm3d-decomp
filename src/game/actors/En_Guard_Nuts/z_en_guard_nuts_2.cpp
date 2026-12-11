/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Guard_Nuts/z_en_guard_nuts.c: EnGuardNuts_Burrow, which EnGuardNuts_Wait calls out of
 * line (z_en_guard_nuts.cpp would inline it). Body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d; it copies floorHeight to digPos.y with CopyF32 and sets the flags before targetHeadPos.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Guard_Nuts/z_en_guard_nuts.h"

extern "C" {

#ifdef NON_MATCHING
// 16 words off: the game sets up EffectSsHahen_SpawnBurst's stack arguments in pairs (strd from r2/r3 and r0/r1) with
// floorHeight in r2; armcc uses stm and holds it in r1. MM3D sets the flags before targetHeadPos (chosen because it
// matches).
void EnGuardNuts_Burrow(EnGuardNuts* self, PlayState* play) {
    Vec3f digPos;

    EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_DIG);
    Math_Vec3f_Copy(&digPos, &self->actor.world.pos);
    CopyF32(&digPos.y, &self->actor.floorHeight);
    EffectSsHahen_SpawnBurst(play, &digPos, 4.0f, 0, 10, 3, 15, HAHEN_OBJECT_DEFAULT, 10, -1);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->targetHeadPos.y = 0;
    self->targetHeadPos.x = self->targetHeadPos.y;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
    self->actionFunc = EnGuardNuts_SetupUnburrow;
}
#endif
}
