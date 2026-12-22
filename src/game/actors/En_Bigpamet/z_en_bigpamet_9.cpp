/* armcc 5.04 b82 matched TU. */
/* FUN_003bb144 (0x3BB144): has the Snapper turn for its timer, then sends it off, along the wall if it is at one.
 * Written from the game's code. */
#include "z_en_bigpamet.h"

extern "C" {

void FUN_003bb144(EnBigpamet* self, PlayState* play) {
    self->unk_29E--;
    self->actor.shape.rot.y += 0x2755;
    Actor_PlaySfx_Flagged(&self->actor, 0x1000606);
    if (self->unk_29E == 0) {
        self->actor.speed = 10.0f;
        if (self->actor.bgCheckFlags & 8) {
            s16 diff = self->actor.yawTowardsPlayer - self->actor.wallYaw;
            self->actor.bgCheckFlags &= ~8;
            if (diff > 0x3C00) {
                self->actor.world.rot.y = self->actor.wallYaw + 0x3C00;
            } else if (diff < -0x3C00) {
                self->actor.world.rot.y = self->actor.wallYaw - 0x3C00;
            } else {
                self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            }
        } else {
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        }
        self->actionFunc = FUN_00273440;
    }
}
}
