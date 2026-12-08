/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Okuta/z_en_syateki_okuta.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's calls:
 * EnSyatekiOkuta_Hide asks FUN_004cfac0 (Animation_OnFrame with its 2/3 step) where mm calls Animation_OnFrame,
 * and EnSyatekiOkuta_SetupDoNothing plays the appear animation by index (FUN_00516e28). EnSyatekiOkuta_SpawnSplash
 * and EnSyatekiOkuta_SetupDoNothing are static because MM3D inlines them.
 * EnSyatekiOkuta_Appear asks FUN_004cfac0 where mm calls Animation_OnFrame, and inlines the static
 * EnSyatekiOkuta_IsHiddenByAnotherOctorok and EnSyatekiOkuta_SetupFloat; EnSyatekiOkuta_Float inlines the static
 * EnSyatekiOkuta_SetupHide. Both setups call Actor_ChangeAnimationByInfo2 (MM3D's second
 * Actor_ChangeAnimationByInfo). EnSyatekiOkuta_Float compares the Shooting Gallery Man's octorokState with
 * SG_OCTO_STATE_INITIAL, 105 in MM3D where mm has 70 (times 1.5 for 30 frames a second; see z_en_syateki_man.h).
 */
#include "game/actors/En_Syateki_Okuta/z_en_syateki_okuta.h"
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

static void EnSyatekiOkuta_SpawnSplash(EnSyatekiOkuta* self, PlayState* play) {
    EffectSsGSplash_Spawn(play, &self->actor.home.pos, NULL, NULL, 0, 800);
}

static void EnSyatekiOkuta_SetupDoNothing(EnSyatekiOkuta* self) {
    FUN_00516e28(&self->skelAnime, SG_OCTO_ANIM_APPEAR, 0.0f);
    self->actor.draw = NULL;
    Actor_SetScale(&self->actor, 0.01f);
    self->actionFunc = EnSyatekiOkuta_DoNothing;
}

void EnSyatekiOkuta_DoNothing(EnSyatekiOkuta* self, PlayState* play) {
}

void EnSyatekiOkuta_Hide(EnSyatekiOkuta* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        EnSyatekiOkuta_SpawnSplash(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    } else if (FUN_004cfac0(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
        EnSyatekiOkuta_SetupDoNothing(self);
    }
}

static s32 EnSyatekiOkuta_IsHiddenByAnotherOctorok(EnSyatekiOkuta* self) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;
    s32 index = SG_OCTO_GET_INDEX(&self->actor);

    if ((index == SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_BACK, SG_OCTO_COL_CENTER)) ||
        (index == SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_CENTER, SG_OCTO_COL_CENTER))) {
        if (SG_OCTO_GET_TYPE(syatekiMan->octorokFlags, SG_OCTO_INDEX_DIRECTLY_IN_FRONT(index)) != SG_OCTO_TYPE_NONE) {
            return true;
        }

        if ((index == SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_BACK, SG_OCTO_COL_CENTER)) &&
            (SG_OCTO_GET_TYPE(syatekiMan->octorokFlags, SG_OCTO_INDEX_FOR_POS(SG_OCTO_ROW_FRONT, SG_OCTO_COL_CENTER)) !=
             SG_OCTO_TYPE_NONE)) {
            return true;
        }
    }

    return false;
}

static void EnSyatekiOkuta_SetupFloat(EnSyatekiOkuta* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiOkutaAnimationInfo, SG_OCTO_ANIMINFO_FLOAT);
    self->actionFunc = EnSyatekiOkuta_Float;
}

static void EnSyatekiOkuta_SetupHide(EnSyatekiOkuta* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiOkutaAnimationInfo, SG_OCTO_ANIMINFO_HIDE);
    self->actionFunc = EnSyatekiOkuta_Hide;
}

void EnSyatekiOkuta_Appear(EnSyatekiOkuta* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3)) {
        if (EnSyatekiOkuta_IsHiddenByAnotherOctorok(self)) {
            return;
        }

        EnSyatekiOkuta_SpawnSplash(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_JUMP);
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
        EnSyatekiOkuta_SetupFloat(self);
    }
}

void EnSyatekiOkuta_Float(EnSyatekiOkuta* self, PlayState* play) {
    EnSyatekiMan* syatekiMan = (EnSyatekiMan*)self->actor.parent;

    if (syatekiMan->octorokState >= SG_OCTO_STATE_INITIAL) {
        EnSyatekiOkuta_SetupHide(self);
    }
}
}
