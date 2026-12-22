/* armcc 5.04 b82 matched TU. */
/* FUN_0015e8c8 (0x15E8C8), mm's CutsceneManager_ClearWaiting (Play_Main calls it). From zeldaret/mm
 * (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eventmgr.c.
 * Body unchanged. */
#include "global.h"

extern "C" {

extern u8 sWaitingCutsceneList[16];

void FUN_0015e8c8(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sWaitingCutsceneList); i++) {
        sWaitingCutsceneList[i] = 0;
    }
}
}
