/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.c. Function bodies as mm's but for `this`, which
 * is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnSyatekiDekunuts_GameEnd and EnSyatekiDekunuts_WaitToEmerge wait until waitTimer is over 30 (mm's 20, x1.5).
 * EnSyatekiDekunuts_Burrow waits until timer is over 240 (mm's 160, x1.5) and checks the end frame with FUN_004cfac0
 * (skelAnime, endFrame, 2.0f / 3) where mm calls Animation_OnFrame; EnSyatekiDekunuts_Emerge does the same.
 * EnSyatekiDekunuts_LookAround compares `timer > timeToBurrow` (mm: `timeToBurrow < timer`).
 * Animations change with Actor_ChangeAnimationByInfo2 and an animation index table (sEnSyatekiDekunutsAnimationInfo,
 * mm's sAnimationInfo). EnSyatekiDekunuts_SetupEmerge, EnSyatekiDekunuts_SetupLookAround,
 * EnSyatekiDekunuts_SetupBurrow and EnSyatekiDekunuts_SetupGameEnd are static (MM3D inlines them);
 * EnSyatekiDekunuts_Burrow calls EnSyatekiDekunuts_SetupWaitToEmerge out of line. */
#include "game/actors/En_Syateki_Dekunuts/z_en_syateki_dekunuts.h"
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiDekunuts_GameEnd(EnSyatekiDekunuts* self, PlayState* play) {
    if (self->waitTimer > 30) {
        EnSyatekiDekunuts_SetupWaitForSignal(self);
        self->waitTimer = 0;
    } else {
        self->waitTimer++;
    }
}

static void EnSyatekiDekunuts_SetupEmerge(EnSyatekiDekunuts* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiDekunutsAnimationInfo, SG_DEKU_ANIM_UP);
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actionFunc = EnSyatekiDekunuts_Emerge;
}

void EnSyatekiDekunuts_WaitToEmerge(EnSyatekiDekunuts* self, PlayState* play) {
    if (self->waitTimer > 30) {
        EnSyatekiDekunuts_SetupEmerge(self);
        self->waitTimer = 0;
    } else {
        self->waitTimer++;
    }
}

static void EnSyatekiDekunuts_SetupLookAround(EnSyatekiDekunuts* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiDekunutsAnimationInfo, SG_DEKU_ANIM_LOOK_AROUND);
    if (SG_DEKU_GET_TYPE(&self->actor) != SG_DEKU_TYPE_BONUS) {
        self->actionFunc = EnSyatekiDekunuts_LookAround;
    } else {
        self->actionFunc = EnSyatekiDekunuts_BonusLookAround;
    }
}

void EnSyatekiDekunuts_Emerge(EnSyatekiDekunuts* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        EnSyatekiDekunuts_SetupLookAround(self);
    }

    if (self->headdressType == SG_DEKU_HEADDRESS_TYPE_FLIPPED_UP) {
        Math_SmoothStepToS(&self->headdressRotZ, -0x8000, 5, 0x1000, 0x100);
    }

    self->timer++;
}

static void EnSyatekiDekunuts_SetupBurrow(EnSyatekiDekunuts* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiDekunutsAnimationInfo, SG_DEKU_ANIM_BURROW);
    self->actionFunc = EnSyatekiDekunuts_Burrow;
}

void EnSyatekiDekunuts_LookAround(EnSyatekiDekunuts* self, PlayState* play) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if ((self->timer > self->timeToBurrow) || (syatekiMan->shootingGameState != SG_GAME_STATE_RUNNING)) {
        EnSyatekiDekunuts_SetupBurrow(self);
    }

    self->timer++;
}

static void EnSyatekiDekunuts_SetupGameEnd(EnSyatekiDekunuts* self) {
    self->actionFunc = EnSyatekiDekunuts_GameEnd;
}

void EnSyatekiDekunuts_Burrow(EnSyatekiDekunuts* self, PlayState* play) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if (syatekiMan->shootingGameState == SG_GAME_STATE_RUNNING) {
        if ((self->timer > 240) && FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->timer = 0;
            EnSyatekiDekunuts_SetupWaitToEmerge(self);
        } else {
            self->timer++;
        }
    } else {
        EnSyatekiDekunuts_SetupGameEnd(self);
    }
}
}
