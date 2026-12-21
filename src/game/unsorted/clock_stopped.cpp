/* armcc 5.04 b82 matched TU. */
/* Play_ClockStopped: true in the moon's scenes (the Moon, Majora's lair and the four child dungeons), where the clock
 * stops. Written from the game's code; mm has no single function for it. */
#include "global.h"

extern "C" s32 Play_ClockStopped(PlayState* play) {
    s16 sceneNum = play->sceneNum;

    if (sceneNum == SCENE_SOUGEN || sceneNum == SCENE_LAST_DEKU || sceneNum == SCENE_LAST_GORON ||
        sceneNum == SCENE_LAST_ZORA || sceneNum == SCENE_LAST_LINK || sceneNum == SCENE_LAST_BS) {
        return true;
    }
    return false;
}
