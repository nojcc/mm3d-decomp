/* armcc 5.04 b82 matched TU. */
/* FUN_0011e700 (0x11E700): calls FUN_0013540c on the message manager with DAT_0072f7f0 and 1, and returns 3. Written
 * from the game's code. */
#include "global.h"

extern "C" {

void FUN_0013540c(MessageMgr* mgr, void* a, s32 b); // 0x13540C

s32 FUN_0011e700(void) {
    FUN_0013540c(MessageMgr_Get(), DAT_0072f7f0, 1);
    return 3;
}
}
