/* armcc 5.04 b82 matched TU. */
/* FUN_0048ae18 (0x48AE18): scene command 0x1C: points the scene's map data into the scene once and hands it on.
 * Written from the game's code. */
#include "global.h"
#include "z3Dscene.h"

extern "C" {

bool FUN_0048ae18(char* scene, PlayState* play, SceneCmd* cmd) {
    if (!(cmd->mapData.flags & SCENE_CMD_FLAG_RELOCATED)) {
        cmd->mapData.data = (MapDataScene*)(scene + (u32)cmd->mapData.data);
        cmd->mapData.data->rooms = scene + (u32)cmd->mapData.data->rooms;
        cmd->mapData.flags |= SCENE_CMD_FLAG_RELOCATED;
    }
    FUN_002ea760(play);
    if (play->unk_CCA4 != 0) {
        FUN_00464968(play, cmd->mapData.data);
    } else {
        FUN_0032d658(play, cmd->mapData.data);
    }
    return true;
}
}
