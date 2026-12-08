/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ossan/z_en_ossan.c:
 * EnOssan_StartShopping, which MM3D calls out of line from EnOssan_LookToShopkeeperFromShelf (z_en_ossan.cpp), and
 * EnOssan_Hello, which inlines it. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and
 * MM3D's: EnOssan_StartShopping does not set the A button's action (mm's Interface_SetAButtonDoAction(play,
 * DO_ACTION_DECIDE)); EnOssan_Hello's advance test has no EnOssan_TestEndInteraction term, and its stamp sound plays on
 * frame 26 of the 30 fps animation (FUN_004cfac0(&skelAnime, 26.0f, 2.0f / 3)) where mm's Animation_OnFrame tests
 * frame 18. EnOssan_SetupAction and EnOssan_RotateHead are static because MM3D inlines them. */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

static void EnOssan_SetupAction(EnOssan* self, EnOssanActionFunc action) {
    self->actionFunc = action;
}

static void EnOssan_RotateHead(EnOssan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->actor.params == ENOSSAN_PART_TIME_WORKER) {
        if (player->transformation == PLAYER_FORM_ZORA) {
            Math_SmoothStepToS(&self->partTimerHeadRot.y, self->headRot.y, 3, 0x7D0, 0);
        } else if (self->flags & LOOKED_AT_PLAYER) {
            Math_SmoothStepToS(&self->partTimerHeadRot.y, 0x1F40, 3, 0x7D0, 0);
        } else {
            Math_SmoothStepToS(&self->partTimerHeadRot.y, self->headRot.y, 3, 0x7D0, 0);
            if (ABS_ALT(self->partTimerHeadRot.y - self->headRot.y) < 16) {
                self->flags |= LOOKED_AT_PLAYER;
            }
        }
    }
}

void EnOssan_StartShopping(PlayState* play, EnOssan* self) {
    EnOssan_SetupAction(self, EnOssan_FaceShopkeeper);
    Message_ContinueTextbox(play, 0x640);
    self->stickRightPrompt.isEnabled = true;
    self->stickLeftPrompt.isEnabled = true;
}

void EnOssan_Hello(EnOssan* self, PlayState* play) {
    AnimationInfoS* animationInfo = sEnOssanAnimationInfoList[self->actor.params];
    u8 talkState = Message_GetState(&play->msgCtx);
    s32 pad;
    Player* player = GET_PLAYER(play);

    EnOssan_RotateHead(self, play);
    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if ((self->animIndex == ANI_ANIM_APOLOGY_LOOP) && (self->actor.params == ENOSSAN_PART_TIME_WORKER)) {
            self->animIndex = ANI_ANIM_STANDING_NORMAL_LOOP_2;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, animationInfo, ANI_ANIM_STANDING_NORMAL_LOOP_2);
        }
        self->flags &= ~LOOKED_AT_PLAYER;
        if (player->transformation == PLAYER_FORM_DEKU) {
            EnOssan_EndInteraction(play, self);
        } else if (self->flags & END_INTERACTION) {
            self->flags &= ~END_INTERACTION;
            EnOssan_EndInteraction(play, self);
        } else {
            EnOssan_StartShopping(play, self);
        }
    }
    if ((talkState == TEXT_STATE_AWAITING_NEXT) && (self->actor.params == ENOSSAN_PART_TIME_WORKER) &&
        (player->transformation == PLAYER_FORM_ZORA) && Message_ShouldAdvance(play)) {
        self->animIndex = ANI_ANIM_APOLOGY_LOOP;
        SubS_ChangeAnimationByInfoS(&self->skelAnime, animationInfo, ANI_ANIM_APOLOGY_LOOP);
    }
    if ((self->animIndex == FSN_ANIM_SLAM_COUNTER_LOOP) && FUN_004cfac0(&self->skelAnime, 26.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_HANKO);
    }
}
}
