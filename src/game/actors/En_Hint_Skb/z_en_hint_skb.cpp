/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the MM3D
 * differences below.
 * func_80C1FE0C, func_80C1FE30, func_80C1FF30, func_80C21414, func_80C20484, func_80C20274 and func_80C208BC are
 * static: MM3D inlines them. skelAnime.unk_3C.animation holds the skeleton's index of gStalchildSitLaughAnim
 * (STALCHILD_ANIM_SIT_LAUGH, 15) where mm holds the animation.
 * func_80C1FF30 (inlined into func_80C2016C) changes to sAnimationInfo entry 15 where the action was FUN_0049ddd0 and
 * to STALCHILD_HINT_ANIM_ATTACK otherwise (mm always to STALCHILD_HINT_ANIM_ATTACK), and clears MM3D's unk_FE4.
 * func_80C20590 and func_80C2069C set the red colour filter with intensity 160 for 21 frames (mm's 255 and 8).
 * func_80C2077C starts with the mask test mm's func_80C20D64 makes for it: without the Captain's Hat the Stalchild
 * turns hostile again (flags, hintId TATL_HINT_ID_STALCHILD, textId 0) and sits or walks, and the function returns. It
 * pauses the message with FUN_00606b1c(MessageMgr_Get()->window, 1) (mm's msgMode = MSGMODE_PAUSED) and changes to
 * sAnimationInfo entry 17 where mm changes to STALCHILD_HINT_ANIM_STAND_UP_MORPH_8.
 * FUN_00427f3c (mm's EnHintSkb_Destroy) also frees the skeleton (0x427F54). */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

void func_80C204F0(EnHintSkb* self, PlayState* play) {
    if (!(self->unk_FDC & 8)) {
        return;
    }

    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x10);
    Actor_Kill(&self->actor);
}

static void func_80C1FE0C(EnHintSkb* self) {
    self->actionFunc = func_80C1FE20;
}

static void func_80C1FE30Inline(EnHintSkb* self) {
    Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_WALK);
    self->actor.speed = 1.6f;
    self->actionFunc = func_80C1FE80;
}

static void func_80C1FF30Inline(EnHintSkb* self) {
    self->collider.base.atFlags &= ~AT_BOUNCED;
    self->actor.speed = 0.0f;
    if (self->actionFunc != FUN_0049ddd0) {
        Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_ATTACK);
    } else {
        Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, 15);
    }
    self->actionFunc = func_80C1FF88;
    self->unk_FE4 = 0;
}

static s32 func_80C21414(EnHintSkb* self) {
    if (Actor_IsFacingPlayer(&self->actor, 0x11C7) && (self->actor.xzDistToPlayer < 60.0f)) {
        return true;
    }
    return false;
}

static void func_80C20484(EnHintSkb* self) {
    Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_COLLAPSE);
    self->unk_FDC |= 4;
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.speed = -6.0f;
    }
    self->actionFunc = func_80C204F0;
}

static void func_80C20274(EnHintSkb* self) {
    if (self->skelAnime.unk_3C.animation == STALCHILD_ANIM_SIT_LAUGH) {
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_STAND_UP_MORPH_8);
        self->actor.gravity = -1.0f;
        self->actor.speed = 1.0f;
    } else {
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_STAGGER_MORPH_4);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.speed = -4.0f;
        }
    }
    Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_DAMAGE);
    self->actionFunc = func_80C20334;
}

static void func_80C208BC(EnHintSkb* self) {
    self->actionFunc = func_80C208D0;
}

void func_80C2016C(EnHintSkb* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->actor.speed < 0.0f) {
            self->actor.speed += 0.05f;
        }
    }

    if ((self->actor.colorFilterTimer == 0) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        if (self->actor.colChkInfo.health == 0) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_STALKID_DEAD);
            func_80C20484(self);
        } else if (self->skelAnime.unk_3C.animation == STALCHILD_ANIM_SIT_LAUGH) {
            func_80C1FE0C(self);
        } else if (func_80C21414(self)) {
            func_80C1FF30Inline(self);
        } else {
            func_80C1FE30Inline(self);
        }
    }
}

void func_80C20590(EnHintSkb* self, PlayState* play) {
    if (self->drawDmgEffTimer == 0) {
        self->drawDmgEffTimer = 0;
        self->drawDmgEffScale = 0.0f;
        self->drawDmgEffAlpha = 0.0f;
        if (self->actor.colChkInfo.health != 0) {
            Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
            Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_STAGGER_MORPH_4);
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_DAMAGE);
            self->unk_FDC |= 1;
            func_80C20274(self);
        } else {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_STALKID_DEAD);
            func_80C20484(self);
        }
    } else if (self->drawDmgEffTimer == 1) {
        func_80C21468(self, play);
    }
}

void func_80C2069C(EnHintSkb* self, PlayState* play) {
    if (self->drawDmgEffTimer == 0) {
        self->drawDmgEffTimer = 0;
        self->drawDmgEffScale = 0.0f;
        self->drawDmgEffAlpha = 0.0f;
        if (self->actor.colChkInfo.health != 0) {
            Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
            Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_STAGGER_MORPH_4);
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_DAMAGE);
            self->unk_FDC |= 1;
            func_80C20274(self);
        } else {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_STALKID_DEAD);
            func_80C20484(self);
        }
    }
}

void func_80C2077C(EnHintSkb* self, PlayState* play) {
    if (Player_GetMask(play) != PLAYER_MASK_CAPTAIN) {
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.hintId = TATL_HINT_ID_STALCHILD;
        self->actor.textId = 0;
        if (self->skelAnime.unk_3C.animation == STALCHILD_ANIM_SIT_LAUGH) {
            func_80C1FE0C(self);
        } else {
            func_80C1FE30Inline(self);
        }
        return;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_3E0 = 1;
        if (self->unk_3DC == 0) {
            self->unk_3DC = 1;
            Message_StartTextbox(play, 0x1147, &self->actor);
            self->unk_3E6 = 0x1147;
            if (self->skelAnime.unk_3C.animation == STALCHILD_ANIM_SIT_LAUGH) {
                FUN_00606b1c(MessageMgr_Get()->window, 1);
                self->actor.speed = 2.4f;
                self->actor.gravity = -1.0f;
                self->actor.velocity.y = 3.0f;
                Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, 17);
            }
        } else {
            Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_SALUTE);
            Message_StartTextbox(play, 0x1148, &self->actor);
            self->unk_3E6 = 0x1148;
        }
        func_80C208BC(self);
    } else if ((self->actor.xzDistToPlayer < 100.0f) && !(self->collider.base.acFlags & AC_HIT)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}

void FUN_00427f3c(Actor* thisx, PlayState* play) {
    EnHintSkb* self = (EnHintSkb*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
