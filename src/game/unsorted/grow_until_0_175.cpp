/* armcc 5.04 b82 matched TU. */
/* FUN_002ab688 (0x2AB688): grows the actor until 0.175, then sets its switch and removes it. Written from the game's
 * code. */
#include "global.h"

struct Unk2AB688 {
    /* 0x0 */ Actor actor;
}; // size = 0x1F8

extern "C" {

void FUN_002ab688(Actor* thisx, PlayState* play) {
    Unk2AB688* self = (Unk2AB688*)thisx;
    self->actor.scale.x *= 1.479727f;
    if (self->actor.scale.x > 0.17495999f) {
        s32 flag = ((self->actor.params >> 8) & 0x40) | ((self->actor.params >> 6) & 0x3F);
        if (flag != 0) {
            Flags_SetSwitch(play, flag);
        }
        Actor_Kill(&self->actor);
        return;
    }
    self->actor.scale.y = self->actor.scale.x;
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
}
}
