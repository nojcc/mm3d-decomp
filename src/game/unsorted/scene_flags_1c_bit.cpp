/* armcc 5.04 b82 matched TU. */
/* FUN_004e478c (0x4E478C): whether bit 4 - N of the scene flags word at +0x1C of the original scene's entry is set,
 * where N is its second argument. Written from the game's code. */
#include "global.h"

extern "C" {

s16 Play_GetOriginalSceneId(s16 sceneId); // 0x1908F8

bool FUN_004e478c(PlayState* play, s32 index) {
    return (gCommonData.save.permanentSceneFlags[Play_GetOriginalSceneId(play->sceneNum)].unk_1C &
            gBitFlags[4 - index]) != 0;
}
}
