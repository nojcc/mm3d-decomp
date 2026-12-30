/* armcc 5.04 b82 matched TU. */
/* FUN_0044a760 (0x44A760): puts Twinmold's target far away in a random direction. Written from the game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_0044a760(Boss02* self, PlayState* play) {
    f32 dist = 6000.0f;
    if (play->sBlueTwinmold == self) {
        dist = 6000.0f * 0.6f;
    }
    s16 yaw = Rand_ZeroFloat(65536.0f);
    self->unk_270.x = Math_SinS(yaw) * dist * play->sGiantModeScaleFactor;
    self->unk_270.z = Math_CosS(yaw) * dist * play->sGiantModeScaleFactor;
}
}
