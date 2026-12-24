/* armcc 5.04 b82 matched TU. */
/* FUN_00345fec (0x345FEC): once flagged, plays the first animation and turns to the next path point. Written from the
 * game's code. */
#include "global.h"
#include "unk_345fec.h"

extern "C" {

void FUN_00345fec(Unk345FEC* self, PlayState* play) {
    if (self->flags & 1) {
        self->unk_1420 = FUN_00345f2c;
        FUN_0046bf8c(self->skelAnime, (struct AnimationHeader*)0, 1.0f, 0.0f, 36.0f, 2, 0.0f);
        self->actionFunc = FUN_00411fbc;
        Vec3s* point = &((Vec3s*)Lib_SegmentedToVirtual(self->path->points))[self->waypoint];
        f32 x = point->x - self->actor.world.pos.x;
        f32 z = point->z - self->actor.world.pos.z;
        self->yaw = Math_Atan2S_XY(z, x);
        self->height = point->y;
    }
}
}
