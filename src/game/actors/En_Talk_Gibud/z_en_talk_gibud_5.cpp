/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.c.
 * EnTalkGibud_AttemptPlayerFreeze, with EnTalkGibud_SetupWalkToPlayer and EnTalkGibud_TurnTowardsPlayer inlined, in
 * mm's order. `this` is `self`. MM3D's: the times are 3 / 2 of mm's and the turns 2 / 3, it does not shake the
 * controller, and it clears the animation's unk_89. */
#include "game/actors/En_Talk_Gibud/z_en_talk_gibud.h"

extern "C" {

#ifdef NON_MATCHING
// About 25 words off.
static void EnTalkGibud_SetupWalkToPlayer(EnTalkGibud* self);
static void EnTalkGibud_TurnTowardsPlayer(EnTalkGibud* self, PlayState* play);

void EnTalkGibud_AttemptPlayerFreeze(EnTalkGibud* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 rot = self->actor.shape.rot.y + self->headRot.y + self->torsoRot.y;
    s16 yaw = BINANG_SUB(self->actor.yawTowardsPlayer, rot);

    if (ABS_ALT(yaw) < 0x2008) {
        player->actor.freezeTimer = 90;
        FUN_002d4b90(play, &self->actor);
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_AIM);
        EnTalkGibud_SetupWalkToPlayer(self);
    }

    EnTalkGibud_TurnTowardsPlayer(self, play);
}

static void EnTalkGibud_SetupWalkToPlayer(EnTalkGibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_WALK);
    self->actor.speed = 0.4f;

    if (self->actionFunc == EnTalkGibud_AttemptPlayerFreeze) {
        self->headShakeTimer = 120;
    } else {
        self->headShakeTimer = 30;
    }

    self->actionFunc = EnTalkGibud_WalkToPlayer;
}

static void EnTalkGibud_TurnTowardsPlayer(EnTalkGibud* self, PlayState* play) {
    s16 headAngle = self->actor.yawTowardsPlayer - self->actor.shape.rot.y - self->torsoRot.y;
    s16 upperBodyAngle = CLAMP(headAngle, -333, 333);

    headAngle -= self->headRot.y;
    headAngle = CLAMP(headAngle, -333, 333);

    if (BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y) >= 0) {
        self->torsoRot.y += ABS_ALT(upperBodyAngle);
        self->headRot.y += ABS_ALT(headAngle);
    } else {
        self->torsoRot.y -= ABS_ALT(upperBodyAngle);
        self->headRot.y -= ABS_ALT(headAngle);
    }

    self->torsoRot.y = CLAMP(self->torsoRot.y, -0x495F, 0x495F);
    self->headRot.y = CLAMP(self->headRot.y, -0x256F, 0x256F);
}
#endif
}
