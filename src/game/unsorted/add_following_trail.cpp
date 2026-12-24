/* armcc 5.04 b82 matched TU. */
/* FUN_00389aac (0x389AAC): makes a set of lights, binds the scene's to it for a position and hands it on. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void* FUN_00389aac(PlayState* play, Vec3f* refPos, s32 arg2, s32 arg3, void* a, void* b, f32 arg6) {
    void* lights = FUN_001efc7c(&play->lightCtx, play->unk_0100, arg2);

    FUN_001e7244(lights, play->lightCtx.listHead, refPos, play, arg3, arg6);
    FUN_001e996c(lights, a, b);
    return lights;
}
}
