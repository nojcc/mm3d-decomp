/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ssh/z_en_ssh.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnSsh_ChangeAnim, EnSsh_Idle,
 * EnSsh_Drop and EnSsh_IsCloseToLink are FUN_00388e84, FUN_00346dd4, FUN_00260fb8 and FUN_003c24e4, by the places they
 * are used in.
 * FUN_00346dd4 is mm's EnSsh_Idle, with a sound every 96 frames (0x346EE8; mm's 64). FUN_00346ce4 and FUN_005925f0 are
 * set where mm sets EnSsh_Talk and EnSsh_Return. */
#include "game/actors/En_Ssh/z_en_ssh.h"

extern "C" {

static void EnSsh_SetupAction(EnSsh* self, EnSshActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static void EnSsh_SetDropAnimation(EnSsh* self) {
    if (self->unkTimer == 0) {
        self->animTimer = FUN_00388e84(self, SSH_ANIM_DROP);
    }
    self->actor.velocity.y = -10.0f;
}

static void EnSsh_Bob(EnSsh* self, PlayState* play) {
    f32 bobVel = 0.5f;

    if (play->frames & 8) {
        bobVel *= -1.0f;
    }
    Math_SmoothStepToF(&self->actor.velocity.y, bobVel, 0.4f, 1000.0f, 0.0f);
}

void EnSsh_Wait(EnSsh* self, PlayState* play) {
    if (FUN_003c24e4(self, play)) {
        EnSsh_SetDropAnimation(self);
        EnSsh_SetupAction(self, FUN_00260fb8);
    } else {
        EnSsh_Bob(self, play);
    }
}

void EnSsh_Land(EnSsh* self, PlayState* play) {
    if ((self->unkTimer != 0) && (DECR(self->unkTimer) == 0)) {
        FUN_00388e84(self, SSH_ANIM_WAIT);
    }

    if ((self->animTimer != 0) && (DECR(self->animTimer) == 0)) {
        FUN_00388e84(self, SSH_ANIM_WAIT);
    }

    if ((self->actor.floorHeight + self->floorHeightOffset) <= self->actor.world.pos.y) {
        EnSsh_SetupAction(self, FUN_00346dd4);
    } else {
        Math_SmoothStepToF(&self->actor.velocity.y, 2.0f, 0.6f, 1000.0f, 0.0f);
    }
}

static void EnSsh_SetReturnAnimation(EnSsh* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_STALTU_UP);
    FUN_00388e84(self, SSH_ANIM_UP);
}

static void func_809756D0(EnSsh* self, PlayState* play) {
    u16 nextTextId;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_SWAMP_SPIDER_HOUSE_MAN)) {
        nextTextId = 0x914;
    } else {
        nextTextId = 0x910;
        SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_SWAMP_SPIDER_HOUSE_MAN);
    }
    Message_StartTextbox(play, nextTextId, &self->actor);
}

void FUN_00346dd4(EnSsh* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_00346ce4;
        func_809756D0(self, play);
        return;
    }

    if ((self->unkTimer != 0) && (DECR(self->unkTimer) == 0)) {
        FUN_00388e84(self, SSH_ANIM_WAIT);
    }

    if ((self->animTimer != 0) && (DECR(self->animTimer) == 0)) {
        FUN_00388e84(self, SSH_ANIM_WAIT);
    }

    if (!FUN_003c24e4(self, play)) {
        EnSsh_SetReturnAnimation(self);
        EnSsh_SetupAction(self, FUN_005925f0);
        return;
    }

    if (DECR(self->sfxTimer) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALTU_LAUGH);
        self->sfxTimer = 96;
    }

    EnSsh_Bob(self, play);

    if ((self->unkTimer == 0) && (self->animTimer == 0) && (self->actor.xzDistToPlayer < 100.0f) &&
        Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
}
