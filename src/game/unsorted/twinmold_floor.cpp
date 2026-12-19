/* armcc 5.04 b82 matched TU. */
/* FUN_00333c4c (0x333C4C): the floor height of Twinmold's arena at a position, called by the code at 0x248CD8 and
 * 0x24A434. 3150.0f is Boss02's giant-mode arena height (mm's z_boss_02.c); MM3D raises the floor by 22 (inner square)
 * or 9 (outer square) times the giant-mode scale. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

f32 FUN_00333c4c(PlayState* play, Vec3f* pos) {
    f32 inner = play->sGiantModeScaleFactor * 110.0f;
    f32 outer = play->sGiantModeScaleFactor * 225.0f;
    f32 floorY = play->sIsInGiantMode ? 3150.0f : 0.0f;

    if ((pos->x < inner) && (pos->x > -inner) && (pos->z < inner) && (pos->z > -inner)) {
        floorY += play->sGiantModeScaleFactor * 22.0f;
    } else if ((pos->x < outer) && (pos->x > -outer) && (pos->z < outer) && (pos->z > -outer)) {
        floorY += play->sGiantModeScaleFactor * 9.0f;
    }
    return floorY;
}
}
