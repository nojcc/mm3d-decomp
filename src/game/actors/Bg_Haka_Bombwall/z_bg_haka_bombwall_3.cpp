/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Bombwall/z_bg_haka_bombwall.c.
 * mm's func_80BD6274. This copy is not the one already named at 0x5837B4, so it is FUN_0028428c.
 * func_80BD5E00 and BgHakaBombwall_SetupPlayCutscene are static because the game inlines them.
 * CutsceneManager_Queue takes MM3D's second argument, 1. The cutscene it queues is FUN_0046dbd4,
 * mm's BgHakaBombwall_PlayCutscene. */
#include "game/actors/Bg_Haka_Bombwall/z_bg_haka_bombwall.h"

extern "C" {

void FUN_0046dbd4(BgHakaBombwall* self, PlayState* play); // 0x46DBD4, mm's BgHakaBombwall_PlayCutscene

#ifdef NON_MATCHING
// One short, 9 off. The hit flag and the null check are predicated; the game branches for each.
static s32 func_80BD5E00(BgHakaBombwall* self) {
    if (self->collider.base.acFlags & AC_HIT) {
        if ((self->collider.base.ac != NULL) &&
            (Math3D_Vec3fDistSq(&self->dyna.actor.world.pos, &self->collider.base.ac->world.pos) < SQ(80.0f))) {
            return true;
        }
    }
    return false;
}

static void BgHakaBombwall_SetupPlayCutscene(BgHakaBombwall* self) {
    self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
    self->actionFunc = FUN_0046dbd4;
}

void FUN_0028428c(BgHakaBombwall* self, PlayState* play) {
    if (func_80BD5E00(self)) {
        BgHakaBombwall_SetupPlayCutscene(self);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif
}
