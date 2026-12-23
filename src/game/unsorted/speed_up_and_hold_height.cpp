/* armcc 5.04 b82 matched TU. */
/* FUN_00541050 (0x541050): turns to its heading, speeds up, holds its height within 1000 of its base, and goes away
 * when far. Written from the game's code. */
#include "global.h"

struct Unk541050 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11FC];
    /* 0x13F4 */ f32 baseY;
    /* 0x13F8 */ char unk_13F8[0x4];
    /* 0x13FC */ s16 heading;
};

extern "C" {

void FUN_00541050(Unk541050* self) {
    self->actor.flags |= 0x20;
    if (self->actor.xzDistToPlayer > 6000.0f) {
        Actor_Kill(&self->actor);
    }
    Math_SmoothStepToS(&self->actor.world.rot.y, self->heading, 2, 0x80, 0x40);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (self->actor.speed < 10.666667f) {
        self->actor.speed += 0.33333334f;
    }
    if (self->actor.world.pos.y > self->baseY + 1000.0f) {
        if (self->actor.velocity.y > 0.0f) {
            self->actor.velocity.y -= 0.26666668f;
        }
    } else {
        if (self->actor.velocity.y < 2.6666667f) {
            self->actor.velocity.y += 0.13333334f;
        }
    }
}
}
