/* armcc 5.04 b82 matched TU. */
/* FUN_00160bc4 (0x160BC4): runs a scene or room file's commands up to code 0x14. FUN_0014d700 (0x14D700): the same,
 * counting how many lists are being run. Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

static inline s32 Run(char* scene, PlayState* play, SceneCmd* cmd) {
    u32 code;

    while (true) {
        code = cmd->base.code;
        if (code == 0x14) {
            break;
        }
        if (code < 32) {
            if (!D_00692758[code](scene, play, cmd)) {
                return false;
            }
        }
        cmd++;
    }
    return true;
}

extern "C" {

s32 FUN_00160bc4(char* scene, PlayState* play, SceneCmd* cmd) {
    u32 code;

    while (true) {
        code = cmd->base.code;
        if (code == 0x14) {
            break;
        }
        if (code < 32) {
            if (!D_00692758[code](scene, play, cmd)) {
                return false;
            }
        }
        cmd++;
    }
    return true;
}

s32 FUN_0014d700(char* scene, PlayState* play, SceneCmd* cmd) {
    s32 result;

    play->unk_CCA4++;
    result = Run(scene, play, cmd);
    play->unk_CCA4--;
    return result;
}
}
