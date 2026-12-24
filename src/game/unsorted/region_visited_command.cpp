/* armcc 5.04 b82 matched TU. */
/* FUN_00469248 (0x469248): scene command 0x19: keeps its byte in the play state and marks the entrance's region as
 * visited. Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_00469248(char* scene, PlayState* play, SceneCmd* cmd) {
    play->unk_C530 = cmd->regionVisited.unk_1;
    gCommonData.save.regionsVisited |= gBitFlags[FUN_00595e70(play, gCommonData.entrance >> 9)];
    return 1;
}
}
