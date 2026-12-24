/* armcc 5.04 b82 matched TU. */
/* FUN_0043aa2c (0x43AA2C): scene command 0x08: takes a room's behavior: its type, its lens mode and the bytes around
 * them. Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_0043aa2c(char* scene, PlayState* play, SceneCmd* cmd) {
    play->roomType = cmd->roomBehavior.gpFlag1;
    play->roomEnvironmentType = cmd->roomBehavior.gpFlag2 & 0xFF;
    play->lensMode = (cmd->roomBehavior.gpFlag2 >> 8) & 1;
    play->msgCtx.unk_360 = (cmd->roomBehavior.gpFlag2 >> 10) & 1;
    if ((cmd->roomBehavior.gpFlag2 >> 11) & 1) {
        play->unk_C266 = cmd->roomBehavior.gpFlag2 >> 24;
    } else {
        play->unk_C266 = 0;
    }
    play->unk_C268 = cmd->roomBehavior.unk_2;
    play->unk_882A = (cmd->roomBehavior.gpFlag2 >> 12) & 1;
    return true;
}
}
