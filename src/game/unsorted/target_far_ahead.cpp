/* armcc 5.04 b82 matched TU. */
/* FUN_003c1f50 (0x3C1F50): puts Twinmold's target far away from it, on the way to a point. Written from the game's
 * code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_003c1f50(Boss02* self, PlayState* play, Vec3f* pos) {
    f32 dist = 6000.0f;
    if (play->sBlueTwinmold == self) {
        dist = 6000.0f * 0.6f;
    }
    s16 yaw = Math_Atan2S(pos->x - self->actor.world.pos.x, pos->z - self->actor.world.pos.z);
    self->unk_270.x = Math_SinS(yaw) * dist * play->sGiantModeScaleFactor;
    self->unk_270.z = Math_CosS(yaw) * dist * play->sGiantModeScaleFactor;
}
}
