/* armcc 5.04 b82 matched TU. */
/* FUN_0043a984 (0x43A984): scene command 0x17: keeps the scene's list of cutscene scripts, and points each script into
 * the scene once. Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

s32 FUN_0043a984(char* scene, PlayState* play, SceneCmd* cmd) {
    s32 i;
    play->csCtx.scriptListCount = cmd->scriptList.scriptListCount;
    u32 offset = cmd->scriptList.offset;
    play->csCtx.scriptList = (CsScriptEntry*)&scene[offset];
    if (!(cmd->scriptList.flags & SCENE_CMD_FLAG_RELOCATED)) {
        for (i = 0; i < play->csCtx.scriptListCount; i++) {
            play->csCtx.scriptList[i].script = scene + (u32)play->csCtx.scriptList[i].script;
        }
        cmd->scriptList.flags |= SCENE_CMD_FLAG_RELOCATED;
    }
    return true;
}
}
