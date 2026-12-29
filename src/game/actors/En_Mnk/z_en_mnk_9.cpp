/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * func_80AB60FC, with three of mm's functions inlined. `this` is `self`. MM3D's: the skeleton is updated by
 * FUN_004cfab0 (0x446AD4), and the water effects are spawned on the frame the animation ends on, which is its start
 * frame when it plays backwards (0x446B30 to 0x446B88), where mm tests frame 0. */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
// About 22 words off: the game keeps the skeleton's address for the frame test (0x446B24), and the registers of play
// and of the sound id are the other way round (0x446AC4, 0x446B14).
static void EnMnk_PlayWalkSfx(EnMnk* self) {
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_WALK);
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_WALK);
    }
}

static void EnMnk_PlayWaterWalkSfx(EnMnk* self) {
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_WALK);
        Actor_PlaySfx(&self->actor, NA_SE_EV_WALK_WATER);
    }
}

static void EnMnk_SpawnWaterEffects(EnMnk* self, PlayState* play) {
    EffectSsGRipple_Spawn(play, &self->actor.world.pos, 150, 500, 0);
    EffectSsGSplash_Spawn(play, &self->actor.world.pos, NULL, NULL, 0, 200);
}

void func_80AB60FC(EnMnk* self, PlayState* play) {
    f32 depthInWater;

    FUN_004cfab0(&self->skelAnime);
    if (FUN_002c09e8(self, 0) != 0) {
        self->pathIndex = self->path->additionalPathIndex;
        if (self->pathIndex == ADDITIONAL_PATH_INDEX_NONE) {
            Flags_SetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor) + 1);
            Actor_Kill(&self->actor);
            return;
        }
    }

    depthInWater = self->actor.depthInWater;
    if (depthInWater > 0.0f) {
        self->actor.world.pos.y += depthInWater;
        if ((self->skelAnime.unk_3C.playSpeed < 0.0f)
                ? FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.startFrame, 2.0f / 3.0f)
                : FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            EnMnk_SpawnWaterEffects(self, play);
        }
        EnMnk_PlayWaterWalkSfx(self);
        return;
    }
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnMnk_PlayWalkSfx(self);
    }
}
#endif
}
