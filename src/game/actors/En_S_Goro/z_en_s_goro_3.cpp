/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.c.
 * EnSGoro_WinterShrineGoron_Idle, with EnSGoro_FindGoronChild, EnSGoro_CheckLullaby and EnSGoro_CheckGKBehavior
 * static: MM3D inlines them. `this` is `self`.
 * MM3D's: EnSGoro_ChangeAnim (the name is ours) also sets the skeleton's byte at +0x89, to whether the
 * table's first animation is 9 or 5 (0x29AC58); EnSGoro_CheckGKBehavior sets snorePhase to 60 first; and the Goron's
 * type is read from params again for each use. FUN_0029abbc is mm's EnSGoro_ShopGoron_FinishUnroll. MM3D's: it plays
 * 0x10000E8 at frame 26 (0x29ABFC to 0x29AC18), and the end of the animation is tested by FUN_0022dc60 at 2/3 speed
 * (0x29AC2C). */
#include "game/actors/En_S_Goro/z_en_s_goro.h"
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

static s32 EnSGoro_FindGoronChild(EnSGoro* self, PlayState* play) {
    self->otherGoron = NULL;
    self->otherGoron = SubS_FindActor(play, self->otherGoron, ACTORCAT_NPC, ACTOR_EN_GK);
    if (self->otherGoron != NULL) {
        return true;
    }
    return false;
}
static void EnSGoro_ChangeAnim(AnimationInfoS* info, SkelAnime* skelAnime, s32 animIndex) {
    SubS_ChangeAnimationByInfoS(skelAnime, info, animIndex);
    skelAnime->unk_89 = (info->animation == (AnimationHeader*)9) || (info->animation == (AnimationHeader*)5);
}
static s32 EnSGoro_CheckLullaby(EnSGoro* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((player->transformation == PLAYER_FORM_GORON) && (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT)) {
        if (play->msgCtx.lastPlayedSong == OCARINA_SONG_GORON_LULLABY) {
            self->animIndex = EN_S_GORO_ANIM_ROLLUP;
            EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);

            self->snorePhase = 0x400 << (EN_S_GORO_GET_MAIN_TYPE(&self->actor) + 1);
            if (!(EN_S_GORO_GET_MAIN_TYPE(&self->actor) & 1)) {
                self->actionFlags |= EN_S_GORO_ACTIONFLAG_SNOREPHASE;
            }
            self->actionFunc = EnSGoro_Sleep;
            return true;
        }
    }
    return false;
}
static s32 EnSGoro_CheckGKBehavior(EnSGoro* self, PlayState* play) {

    if (!EnSGoro_FindGoronChild(self, play)) {
        return false;
    }
    if ((!(self->actionFlags & EN_S_GORO_ACTIONFLAG_GKQUIET_ACKNOWLEDGED)) &&
        ((((EnGk*)self->otherGoron)->unk_4E4 & 0x80) || CHECK_WEEKEVENTREG(WEEKEVENTREG_CALMED_GORON_ELDERS_SON))) {

        self->actionFlags |= EN_S_GORO_ACTIONFLAG_GKQUIET_ACKNOWLEDGED;
        self->animIndex = EN_S_GORO_ANIM_ROLLUP;
        EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
        self->snorePhase = 60;

        self->snorePhase = 0x400 << (EN_S_GORO_GET_MAIN_TYPE(&self->actor) + 1);
        if (!(EN_S_GORO_GET_MAIN_TYPE(&self->actor) & 1)) {
            self->actionFlags |= EN_S_GORO_ACTIONFLAG_SNOREPHASE;
        }
        self->actionFlags |= EN_S_GORO_ACTIONFLAG_SUPPRESS_SNORE;
        self->actionFunc = EnSGoro_Sleep;
        return true;
    }
    return false;
}
void EnSGoro_WinterShrineGoron_Idle(EnSGoro* self, PlayState* play) {
    if (!EnSGoro_CheckLullaby(self, play) && !EnSGoro_CheckGKBehavior(self, play)) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->actionFlags |= EN_S_GORO_ACTIONFLAG_ENGAGED;
            if (self->actionFlags & EN_S_GORO_ACTIONFLAG_EARSCOVERED) {
                self->actionFlags |= EN_S_GORO_ACTIONFLAG_EYESOPEN;
                self->eyeTexIndex = EN_S_GORO_EYETEX_OPEN;
            }
            self->textId = EnSGoro_ShrineGoron_NextTextId(self, play);
            Message_StartTextbox(play, self->textId, &self->actor);
            self->actionFunc = EnSGoro_WinterShrineGoron_Talk;
        } else if ((self->actor.xzDistToPlayer < 250.0f) || self->actor.isLockedOn) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        }
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 5, 0x1000, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
}

void FUN_0029abbc(EnSGoro* self, PlayState* play) {
    s16 endFrame = FUN_00240c0c(&self->skelAnime, sEnSGoroAnimationInfo[self->animIndex].animation);

    if (self->animIndex == EN_S_GORO_ANIM_UNROLL_A) {
        if (FUN_0022dc60(&self->skelAnime, 26.0f, 2.0f / 3)) {
            Player_PlaySfx((Player*)&self->actor, 0x10000E8);
        }
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
            self->animIndex = EN_S_GORO_ANIM_IDLE_STAND;
            EnSGoro_ChangeAnim(sEnSGoroAnimationInfo, &self->skelAnime, self->animIndex);
            Message_StartTextbox(play, self->textId, &self->actor);
            self->actionFunc = EnSGoro_ShopGoron_Talk;
        }
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
