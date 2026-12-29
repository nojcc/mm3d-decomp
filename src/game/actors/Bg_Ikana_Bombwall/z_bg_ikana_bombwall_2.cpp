/* armcc 5.04 b82. NON_MATCHING: see FUN_0028428c. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Bombwall/z_bg_ikana_bombwall.c: FUN_0028428c, mm's func_80BD4F9C, the
 * action BgIkanaBombwall_Init sets for one of the two tiles. func_80BD4F2C is the other's. func_80BD4E44,
 * func_80BD4EAC and func_80BD4FF8 are static: MM3D inlines them. CutsceneManager_Queue takes MM3D's second argument, 1.
 * The action it sets is FUN_0046dbd4, mm's func_80BD503C. */
#include "game/actors/Bg_Ikana_Bombwall/z_bg_ikana_bombwall.h"

extern "C" {

#ifdef NON_MATCHING
// One short, 9 off. The hit flag and the null check are predicated; the game branches for each.
static s32 func_80BD4EAC(BgIkanaBombwall* self) {
    if (self->collider.base.acFlags & AC_HIT) {
        if ((self->collider.base.ac != NULL) &&
            (Math3D_Vec3fDistSq(&self->dyna.actor.world.pos, &self->collider.base.ac->world.pos) < SQ(80.0f))) {
            return true;
        }
    }
    return false;
}

static void func_80BD4FF8(BgIkanaBombwall* self) {
    self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
    self->actionFunc = FUN_0046dbd4;
}

// 8 off, one short, for the same reasons.
static s32 func_80BD4E44(BgIkanaBombwall* self) {
    if (self->collider.base.acFlags & AC_HIT) {
        if ((self->collider.base.ac != NULL) &&
            (Math3D_Vec3fDistSq(&self->dyna.actor.world.pos, &self->collider.base.ac->world.pos) < SQ(75.0f))) {
            return true;
        }
    }
    return false;
}

void func_80BD4F2C(BgIkanaBombwall* self, PlayState* play) {
    if (func_80BD4E44(self)) {
        func_80BD4FF8(self);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}

void FUN_0028428c(BgIkanaBombwall* self, PlayState* play) {
    if (func_80BD4EAC(self)) {
        func_80BD4FF8(self);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif
}
