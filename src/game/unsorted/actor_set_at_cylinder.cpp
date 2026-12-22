/* armcc 5.04 b82 matched TU. */
/* FUN_002201d0 (0x2201D0): sets BgIkanaRay's cylinder as an attack collider (CollisionCheck_SetAT).
 * Written from the game's code. */
#include "game/actors/Bg_Ikana_Ray/z_bg_ikana_ray.h"

extern "C" {

void FUN_002201d0(BgIkanaRay* self, PlayState* play) {
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collision.base);
}
}
