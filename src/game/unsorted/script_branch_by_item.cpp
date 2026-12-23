/* armcc 5.04 b82 matched TU. */
/* FUN_004e7dd8 (0x4E7DD8): goes on by which item is used. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_004e7dd8(Actor* actor, PlayState* play, u8** script, MsgScriptCallback callback, s32* endScript) {
    u8* cmd = *script;
    u16 itemId = SCRIPT_PACK_16(cmd[1], cmd[2]);
    s32 action;
    s16 skip;

    Message_GetState(&play->msgCtx);
    action = FUN_0046870c(play, 2);
    if (action == 0) {
        return true;
    }
    if (action < 0) {
        skip = SCRIPT_PACK_16(cmd[7], cmd[8]);
    } else if (action == itemId) {
        skip = SCRIPT_PACK_16(cmd[3], cmd[4]);
    } else {
        skip = SCRIPT_PACK_16(cmd[5], cmd[6]);
    }
    *script += skip;
    return false;
}
}
