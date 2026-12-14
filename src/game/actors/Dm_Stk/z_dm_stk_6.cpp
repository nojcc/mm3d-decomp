/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * The cutscene is 9 and the wait is Version1. z_dm_stk_5.cpp is the cutscene-11 copy the list also calls Version1.
 * In its own unit so the other matched functions stay as they are. `this` is `self`.
 * IsNext takes 0 and Queue takes 1. */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void FUN_003844bc(DmStk* self, PlayState* play) {
    if (CutsceneManager_IsNext(9, 0)) {
        CutsceneManager_Start(9, &self->actor);
        self->actionFunc = DmStk_ClockTower_WaitForIntroCutsceneVersion1ToEnd;
    } else {
        CutsceneManager_Queue(9, 1);
    }
}
}
