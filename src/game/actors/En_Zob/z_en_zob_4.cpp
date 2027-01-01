/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zob/z_en_zob.c
 * func_80B9FD24, func_80B9FF20, func_80B9FF80, func_80BA005C and func_80BA0318, in their own unit so they do not
 * reschedule the matched functions in z_en_zob.cpp. func_80B9FC0C and func_80B9FC70 are static: MM3D inlines them.
 * EnZob_ChangeAnim takes the morph frames. Where mm's func_80B9FF80 sets msgLength to 0, the game calls FUN_00606b1c on
 * the message window with 1, and its next action is FUN_0030ea58 (mm's func_80B9FE1C).
 * FUN_00575780 (0x575780), written from the game's code, is where mm has func_80BA0610: it speaks up once its cutscene
 * plays.
 * FUN_00381f78 (0x381F78) is mm's func_80BA06BC. MM3D's sets the action to FUN_00575780, which it inlines like
 * func_80B9FD24. Afterwards, whether or not the cue is there, it calls func_80B9FC70 with 0 (0x3820D4), queues
 * csIdList[0] (0x382114) and ends in FUN_00231fb8 (0x382124). */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

static void func_80B9FC0C(EnZob* self) {
    if (self->csIdIndex != -1) {
        if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
        self->csIdIndex = -1;
    }
}

static void func_80B9FC70(EnZob* self, s16 csIdIndex) {
    func_80B9FC0C(self);
    self->csIdIndex = csIdIndex;
}

void func_80B9FD24(EnZob* self, PlayState* play) {
    s32 cueChannel;
    s16 cueId;

    func_80B9F86C(self);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_500)) {
        self->csIdIndex = -1;
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_500);
        cueId = play->csCtx.actorCues[cueChannel]->id;

        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (cueId) {
                case 1:
                    EnZob_ChangeAnim(self, ENZOB_ANIM_8, ANIMMODE_LOOP, -5.0f);
                    break;

                case 2:
                    EnZob_ChangeAnim(self, ENZOB_ANIM_7, ANIMMODE_LOOP, -5.0f);
                    break;
            }
        }
    }
}

void func_80B9FF20(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_SONG_DEMO_DONE) {
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_PROMPT_EVAN_PART2_SECOND_HALF);
        self->actionFunc = func_80B9FE5C;
        func_80B9FC70(self, 2);
    }
}

void func_80B9FF80(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) {
        self->actionFunc = func_80B9FF20;
        self->unk_304 = 6;
        EnZob_ChangeAnim(self, ENZOB_ANIM_1, ANIMMODE_LOOP, -5.0f);
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_FIRST_HALF);
        func_80B9FC70(self, 1);
    } else if (Message_GetState(&play->msgCtx) == TEXT_STATE_11) {
        FUN_00606b1c(MessageMgr_Get()->window, 1);
        self->actionFunc = FUN_0030ea58;
        self->unk_304 = 3;
        EnZob_ChangeAnim(self, ENZOB_ANIM_5, ANIMMODE_ONCE, -5.0f);
        func_80B9FC70(self, 0);
    }
}

void func_80BA005C(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_SONG_DEMO_DONE) {
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_PROMPT_EVAN_PART1_SECOND_HALF);
        self->actionFunc = func_80B9FF80;
        func_80B9FC70(self, 2);
    }
}

void func_80BA0318(EnZob* self, PlayState* play) {
    Message_DisplayOcarinaStaff(play, OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_FIRST_HALF);
    self->unk_304 = 4;
    EnZob_ChangeAnim(self, ENZOB_ANIM_0, ANIMMODE_LOOP, -5.0f);
    self->actionFunc = func_80BA005C;
    func_80B9FC70(self, 1);
}

void FUN_00575780(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Message_StartTextbox(play, 0x120D, &self->actor);
        self->unk_304 = 3;
        EnZob_ChangeAnim(self, ENZOB_ANIM_5, ANIMMODE_ONCE, -5.0f);
        self->actionFunc = func_80BA00BC;
        Player_SetCsActionWithHaltedActors(play, &self->actor, 7);
        self->unk_B8C = true;
    }
}

void FUN_00381f78(EnZob* self, PlayState* play) {
    func_80B9FD24(self, play);
    if (!Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_500)) {
        self->actionFunc = FUN_00575780;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        FUN_00575780(self, play);
    }
    func_80B9FC70(self, 0);
    CutsceneManager_Queue(self->csIdList[0], 1);
    FUN_00231fb8(play);
}
}
