/* FUN_00406344 (0x406344): how many grass fragments to spawn: 3 when gameplayFrames is past PlayState's
 * grassFragmentsFrame (which then moves 30 frames on), else 1 (EnKusa_SpawnFragments, ObjGrassCarry_Fall and
 * 0x4371B8 call it). MM3D's: no zeldaret counterpart. */
#include "global.h"

extern "C" s32 FUN_00406344(PlayState* play) {
    s32 count = 1;

    if (play->gameplayFrames > play->grassFragmentsFrame) {
        play->grassFragmentsFrame = play->gameplayFrames + 30;
        count = 3;
    }
    return count;
}
