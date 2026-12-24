/* armcc 5.04 b82 matched TU. */
/* FUN_001f54a4 (0x1F54A4): as mm's Environment_LerpFog: moves the fog's start and the far plane towards targets, by
 * the adjusted light settings. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001f54a4(PlayState* play, s32 fogNearTarget, s32 fogFarTarget, f32 lerp) {
    play->adjFogNear = (fogNearTarget - play->fogNear) * lerp;
    play->adjZFar = (fogFarTarget - play->zFar) * lerp;
}
}
