/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zob/z_en_zob.c
 * func_80B9FF20, func_80B9FF80, func_80BA005C and func_80BA0318, in their own unit so they do not reschedule the
 * matched functions in z_en_zob.cpp. func_80B9FC0C and func_80B9FC70 are static: MM3D inlines them. EnZob_ChangeAnim
 * takes the morph frames. Where mm's func_80B9FF80 sets msgLength to 0, the game calls FUN_00606b1c on the message
 * window with 1, and its next action is FUN_0030ea58 (mm's func_80B9FE1C). */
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
}
