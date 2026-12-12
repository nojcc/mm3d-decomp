/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_Update, with EnJg_UpdateCollision and EnJg_SpawnBreath inlined. Function bodies as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. The second action compared with FrozenIdle is
 * FUN_0039c330: the candidate list's counterpart for that address is a different actor.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#ifdef NON_MATCHING
// uses CopyF32 (3 sites). 32 off, one word short (91 vs 92). The game copies self into r6 as well as r4;
// the shrine test reads params through that second copy.
static void EnJg_UpdateCollision(EnJg* self, PlayState* play) {
    CopyF32(&self->collider.dim.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->collider.dim.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->collider.dim.pos.z, &self->actor.world.pos.z);

    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 30.0f, 30.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4);
}

static void EnJg_SpawnBreath(EnJg* self, PlayState* play) {
    s16 scale = (Rand_ZeroOne() * 20.0f) + 30.0f;

    if (play->frames % 8 == 0) {
        EffectSsIceSmoke_Spawn(play, &self->breathPos, &self->breathVelocity, &self->breathAccel, scale);
    }
}

void EnJg_Update(Actor* thisx, PlayState* play) {
    EnJg* self = (EnJg*)thisx;

    if ((self->actionFunc != EnJg_FrozenIdle) && (self->actionFunc != FUN_0039c330)) {
        EnJg_UpdateCollision(self, play);
        Actor_MoveWithGravity(&self->actor);
        SkelAnime_Update(&self->skelAnime);

        if ((self->action != EN_JG_ACTION_LULLABY_INTRO_CS) && (!EN_JG_IS_IN_GORON_SHRINE(&self->actor))) {
            EnJg_SpawnBreath(self, play);
        }

        Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    }
    self->actionFunc(self, play);
}
#endif
}
