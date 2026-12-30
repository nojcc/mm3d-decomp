/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tru_Mt/z_en_tru_mt.c.
 * MM3D's: Animation_GetLastFrame is FUN_00240c08, which also takes the skeleton, and Animation_Change is
 * FUN_0046bf8c. The last-frame locals are s32 so the return is used whole. The animation table has 17
 * entries (mm's 16): index 0x10 is accepted.
 * func_80B76BB8 (0x2D6C64): it also stops the actor (0x2D6C84), after the call that reads the message's state
 * (0x2D6C78), and clears unk_C535 (0x2D6CBC).
 * func_80B76C38 (0x2B2968) has func_80B76924 and func_80B76980 inlined; unk_388 steps at 30 frames a second (0x2B29AC:
 * 683 for mm's 0x400). */
#include "game/actors/En_Tru_Mt/z_en_tru_mt.h"

extern "C" {

s32 EnTruMt_ChangeAnim(SkelAnime* skelAnime, s16 animIndex) {
    s32 endFrame;
    s32 startFrame;
    s32 didChange = false;

    if ((animIndex >= KOUME_MT_ANIM_INJURED_LYING_DOWN) && (animIndex < KOUME_MT_ANIM_MAX)) {
        endFrame = sEnTruMtAnimationInfo[animIndex].endFrame;
        if (endFrame < 0) {
            endFrame = FUN_00240c08(skelAnime, sEnTruMtAnimationInfo[animIndex].animation);
        }

        startFrame = sEnTruMtAnimationInfo[animIndex].startFrame;
        if (startFrame < 0) {
            startFrame = FUN_00240c08(skelAnime, sEnTruMtAnimationInfo[animIndex].animation);
        }

        FUN_0046bf8c(skelAnime, sEnTruMtAnimationInfo[animIndex].animation, sEnTruMtAnimationInfo[animIndex].playSpeed,
                     startFrame, endFrame, sEnTruMtAnimationInfo[animIndex].mode,
                     sEnTruMtAnimationInfo[animIndex].morphFrames);
        didChange = true;
    }
    return didChange;
}

static void func_80B76924(EnTruMt* self) {
    self->unk_38E.z = DEG_TO_BINANG(Math_SinS(self->unk_388) * 30.0f);
    self->unk_388 += STEP_30FPS(0x400);
}

static void func_80B76980(EnTruMt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (gCommonData.minigameHiddenScore >= 10) {
        Message_StartTextbox(play, 0x87F, &self->actor);
        SET_EVENTINF(EVENTINF_36);
        SET_EVENTINF(EVENTINF_40);
        player->stateFlags3 &= ~PLAYER_STATE3_400;
        self->actor.speed = 0.0f;
        self->actionFunc = func_80B76BB8;
    } else if (CHECK_EVENTINF(EVENTINF_40)) {
        if (gCommonData.minigameScore > HS_GET_BOAT_ARCHERY_HIGH_SCORE()) {
            HS_SET_BOAT_ARCHERY_HIGH_SCORE((u32)gCommonData.minigameScore);
            SET_EVENTINF(EVENTINF_37);
        }
    }
}

void func_80B76BB8(EnTruMt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    self->actor.speed = 0.0f;
    if (talkState == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            play->nextEntrance = ENTRANCE(TOURIST_INFORMATION, 1);
            play->transitionType = TRANS_TYPE_FADE_WHITE;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
            play->transitionTrigger = TRANS_TRIGGER_START;
        }
    }
}

void func_80B76C38(EnTruMt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    func_80B76924(self);
    func_80B76980(self, play);
    player->stateFlags3 |= PLAYER_STATE3_400;
}
}
