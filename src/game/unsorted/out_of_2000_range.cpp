/* armcc 5.04 b82 matched TU. */
/* FUN_0028a954 (0x28A954): makes an actor's position Twinmold's target. Returns true if a vector is shorter than 2000
 * times the giant's scale, or if Twinmold's first timer is 0. Written from the game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

s32 FUN_0028a954(Actor* thisx, PlayState* play, Actor* target, f32 x, f32 y, f32 z) {
    Boss02* self = (Boss02*)thisx;
    CopyF32(&self->unk_270.x, &target->world.pos.x);
    CopyF32(&self->unk_270.z, &target->world.pos.z);
    f32 range = 2000.0f;
    range *= play->sGiantModeScaleFactor;
    if (SQ(range) > SQ(x) + SQ(y) + SQ(z) || self->unk_1FE[0] == 0) {
        return true;
    }
    return false;
}
}
