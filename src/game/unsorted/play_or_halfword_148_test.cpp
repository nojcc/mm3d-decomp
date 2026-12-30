/* armcc 5.04 b82 matched TU. */
/* FUN_00175ae0 (0x175AE0): returns whether FUN_001cf004 says so for the play state, or FUN_00183510 does for its
 * scene. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00183510(u16 id); // 0x183510

s32 FUN_00175ae0(PlayState* play) {
    return FUN_001cf004(play) || FUN_00183510(play->sceneNum);
}
}
