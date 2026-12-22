/* armcc 5.04 b82 matched TU. */
/* FUN_003e4fe0 (0x3E4FE0): whether Map_GetDungeonSceneIndex gives a dungeon (not -1). Written from the game's code. */
#include "global.h"

extern "C" {

s32 Map_GetDungeonSceneIndex(PlayState* play); // 0x18EFE8

bool FUN_003e4fe0(PlayState* play) {
    if (Map_GetDungeonSceneIndex(play) == -1) {
        return false;
    }
    return true;
}
}
