/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * The list calls this DmStk_ClockTower_StartIntroCutsceneVersion1. The cutscene is 11 and the wait is
 * Version2, so this unit is named for that. In its own unit so the other matched functions stay as they are.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void FUN_0034307c(DmStk* self, PlayState* play) {
    if (CutsceneManager_IsNext(11, 0)) {
        CutsceneManager_Start(11, &self->actor);
        self->actionFunc = DmStk_ClockTower_WaitForIntroCutsceneVersion2ToEnd;
    } else {
        CutsceneManager_Queue(11, 1);
    }
}
}
