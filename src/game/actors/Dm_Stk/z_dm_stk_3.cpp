/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * DmStk_ClockTower_WaitForIntroCutsceneVersion1ToEnd, in its own unit so it does not reschedule the matched
 * functions in z_dm_stk.cpp. `this` is `self`. The moon-call loop is index 33 and the ocarina hand is 3. */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void DmStk_ClockTower_WaitForIntroCutsceneVersion1ToEnd(DmStk* self, PlayState* play) {
    if (play->csCtx.state == CS_STATE_IDLE) {
        self->animIndex = SK_ANIM_CALL_DOWN_MOON_LOOP;
        self->handType = SK_HAND_TYPE_HOLDING_OCARINA;
        DmStk_ChangeAnim(self, play, &self->skelAnime, &sDmStkAnimationInfo[self->animIndex], 0);
        self->actionFunc = DmStk_ClockTower_IdleWithOcarina;
    }
}
}
