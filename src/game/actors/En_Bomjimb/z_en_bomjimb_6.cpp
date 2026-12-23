/* armcc 5.04 b82 matched TU. */
/* FUN_004e7a50 (0x4E7A50): turns its head toward the player while it is near and in front, and waits for them to talk.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

void FUN_004e7a50(EnBomjimb* self, PlayState* play) {
    s16 yaw = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    s16 absYaw = (yaw >= 0) ? yaw : -yaw;

    self->unk_290 = 0;
    if (self->actor.xzDistToPlayer < 200.0f && absYaw < 0x61A8) {
        self->unk_290 = yaw;
        if (self->unk_290 > 0x2710) {
            self->unk_290 = 0x2710;
        } else if (self->unk_290 < -0x2710) {
            self->unk_290 = -0x2710;
        }
    }
    if (!func_80C012FC(self, play)) {
        func_80C013B4(self);
    }
}
}
