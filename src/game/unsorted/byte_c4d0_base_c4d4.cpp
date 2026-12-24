/* armcc 5.04 b82 matched TU. */
/* FUN_00503108 (0x503108): scene command 0x04: keeps the count and the address of the scene's room list. Written from
 * the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_00503108(char* scene, PlayState* play, SceneCmd* cmd) {
    play->roomListCount = cmd->roomList.num;
    play->roomList = scene + cmd->roomList.offset;
    return true;
}
}
