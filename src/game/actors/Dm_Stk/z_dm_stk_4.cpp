/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * DmStk_ClockTower_WaitForIntroCutsceneVersion2ToEnd, in its own unit so the matched functions in the other
 * units stay as they are. `this` is `self`. The floating pose is index 0x26. */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void DmStk_ClockTower_WaitForIntroCutsceneVersion2ToEnd(DmStk* self, PlayState* play) {
    if (play->csCtx.state == CS_STATE_IDLE) {
        self->animIndex = SK_ANIM_FLOATING_ARMS_CROSSED;
        DmStk_ChangeAnim(self, play, &self->skelAnime, &sDmStkAnimationInfo[self->animIndex], 0);
        self->actionFunc = DmStk_ClockTower_Idle;
    }
}
}
