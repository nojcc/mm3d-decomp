/* armcc 5.04 b82 matched TU. */
/* FUN_001f3b78 (0x1F3B78): sets the respawn point up for no argument, else clears a byte. Written from the game's code.
 */
#include "global.h"

extern "C" {

s32 FUN_001f3b78(PlayState* play, s32 arg1) {
    if (arg1 == 0) {
        Play_SetupRespawnPoint(play, 0, 0xBFF);
        if (play->sceneNum == 7) {
            return 1;
        }
    }
    D_007881D8.unk_63B = 0;
    return arg1;
}
}
