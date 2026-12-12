/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c.
 * func_80B9FF80 in its own unit. Where mm sets msgLength to 0, the game calls FUN_00606b1c on the message
 * window with 1. func_80B9FC70 is written out: the game inlines it. The text path leaves csIdIndex at 0
 * and the ocarina path leaves it at 1. The text path's action is FUN_0030ea58 (mm's func_80B9FE1C). */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

#ifdef NON_MATCHING
// 46 off, one word longer. this stays in r5 and the 0xB00 base in r4; the game keeps this in r4.
// The current cutscene id is moved to r1, and the stop is a conditional call.
void func_80B9FF80(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) {
        self->actionFunc = func_80B9FF20;
        self->unk_304 = 6;
        EnZob_ChangeAnim(self, ENZOB_ANIM_1, ANIMMODE_LOOP, -5.0f);
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_FIRST_HALF);
        if (self->csIdIndex != -1) {
            if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
            }
            self->csIdIndex = -1;
        }
        self->csIdIndex = 1;
    } else if (Message_GetState(&play->msgCtx) == TEXT_STATE_11) {
        FUN_00606b1c(MessageMgr_Get()->window, 1);
        self->actionFunc = FUN_0030ea58;
        self->unk_304 = 3;
        EnZob_ChangeAnim(self, ENZOB_ANIM_5, ANIMMODE_ONCE, -5.0f);
        if (self->csIdIndex != -1) {
            if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
            }
            self->csIdIndex = -1;
        }
        self->csIdIndex = 0;
    }
}
#endif
}
