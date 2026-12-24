/* armcc 5.04 b82 matched TU. */
/* FUN_0040c900 (0x40C900): scene command 0x05: sets the wind's direction and speed. Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_0040c900(char* scene, PlayState* play, SceneCmd* cmd) {
    s8 x = cmd->windSettings.x;
    s8 y = cmd->windSettings.y;
    s8 z = cmd->windSettings.z;

    play->windDirection.x = x;
    play->windDirection.y = y;
    play->windDirection.z = z;
    play->windSpeed = cmd->windSettings.speed;
    return 1;
}
}
