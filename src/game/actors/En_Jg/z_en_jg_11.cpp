/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_Freeze. mm's `this` is `self`. MM3D's: he freezes for 1500 frames (mm's 1000), the frame is tested by
 * FUN_0022dc60 at a rate of 2/3 (0x298460; mm: curFrame == endFrame), Actor_Spawn takes one more argument, 1, and its
 * rotZ is 1 where mm passes world.rot.z (0x29847C, 0x2984E0). Where he spawns, curFrame is stored before freezeTimer
 * (0x2984D4, 0x2984D8), the other way round from mm. 0xFF50 is mm's OBJICEPOLY_PARAMS(80, OBJICEPOLY_SWITCH_FLAG_NONE).
 */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void EnJg_Freeze(EnJg* self, PlayState* play) {
    s16 endFrame = FUN_00240c08(&self->skelAnime, sEnJgAnimationInfo[self->animIndex].animation);

    if (self->action == EN_JG_ACTION_SPAWNING) {
        self->action = EN_JG_ACTION_FROZEN_OR_NON_FIRST_THAW;
        self->skelAnime.unk_3C.curFrame = endFrame;
        self->freezeTimer = 1500;
        self->icePoly =
            Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_ICE_POLY, self->actor.world.pos.x, self->actor.world.pos.y,
                        self->actor.world.pos.z, self->actor.world.rot.x, self->actor.world.rot.y, 1, 0xFF50, 1);
        self->animIndex = EN_JG_ANIM_FROZEN_LOOP;
        SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
        self->actionFunc = EnJg_FrozenIdle;
    } else if (self->animIndex == EN_JG_ANIM_FROZEN_START) {
        self->action = EN_JG_ACTION_FROZEN_OR_NON_FIRST_THAW;
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->freezeTimer = 1500;
            self->icePoly =
                Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_ICE_POLY, self->actor.world.pos.x, self->actor.world.pos.y,
                            self->actor.world.pos.z, self->actor.world.rot.x, self->actor.world.rot.y, 1, 0xFF50, 1);
            self->animIndex = EN_JG_ANIM_FROZEN_LOOP;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = EnJg_FrozenIdle;
        }
    }
}
}
