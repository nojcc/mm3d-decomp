/* armcc 5.04 b82 matched TU. */
/* FUN_004fe1a8 (0x4FE1A8): whether two spheres touch, with their overlap and the distance of their centers. Written
 * from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_004fe1a8(Spheref* sphereA, Spheref* sphereB, f32* overlapSize, f32* centerDist) {
    Vec3f diff;
    diff.x = sphereA->center.x - sphereB->center.x;
    diff.y = sphereA->center.y - sphereB->center.y;
    diff.z = sphereA->center.z - sphereB->center.z;
    *centerDist = sqrtf(SQ(diff.x) + SQ(diff.y) + SQ(diff.z));
    *overlapSize = sphereA->radius + sphereB->radius - *centerDist;
    if (*overlapSize > 0.0001f) {
        return true;
    }
    *overlapSize = 0.0f;
    return false;
}
}
