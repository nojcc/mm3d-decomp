/* armcc 5.04 b82 matched TU. */
/* FUN_004e65a8 (0x4E65A8): scene command 0x12: whether the skybox and the sun are off, and two bytes MM3D adds. Written
 * from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_004e65a8(char* scene, PlayState* play, SceneCmd* cmd) {
    play->skyboxDisabled = cmd->skyboxDisables.unk_4;
    play->sunDisabled = cmd->skyboxDisables.unk_5;
    play->unk_86C8 = cmd->skyboxDisables.unk_6;
    play->unk_8916 = cmd->skyboxDisables.unk_7;
    return true;
}
}
