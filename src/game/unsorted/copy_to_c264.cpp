/* armcc 5.04 b82 matched TU. */
/* FUN_0046921c (0x46921C): scene command 0x16: the room's echo, and two halfwords MM3D adds. Written from the game's
 * code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_0046921c(char* scene, PlayState* play, SceneCmd* cmd) {
    play->echo = cmd->echoSettings.echo;
    play->unk_C2BC = cmd->echoSettings.unk_2;
    play->unk_C2BE = cmd->echoSettings.unk_4;
    return 1;
}
}
