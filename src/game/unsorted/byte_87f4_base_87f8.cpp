/* armcc 5.04 b82 matched TU. */
/* FUN_004dd700 (0x4DD700): scene command 0x0F: keeps the count and the address of the scene's light settings. Written
 * from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_004dd700(char* scene, PlayState* play, SceneCmd* cmd) {
    play->numLightSettings = cmd->lightSettingList.num;
    play->lightSettingsList = scene + cmd->lightSettingList.offset;
    return true;
}
}
