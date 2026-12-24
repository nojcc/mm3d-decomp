/* armcc 5.04 b82 matched TU. */
/* FUN_0048ae98 (0x48AE98): scene command 0x15: keeps the scene's sequence and ambience, and passes the spec to
 * FUN_00407310 when no sequence is kept or 0x1000057 plays. Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_0048ae98(char* scene, PlayState* play, SceneCmd* cmd) {
    play->unk_0A80 = cmd->soundSettings.seqId;
    play->unk_0A84 = cmd->soundSettings.ambienceId;
    if (gCommonData.seqId == 255 || FUN_0018eab8(0) == 0x1000057) {
        FUN_00407310(cmd->soundSettings.specId);
    }
    return true;
}
}
