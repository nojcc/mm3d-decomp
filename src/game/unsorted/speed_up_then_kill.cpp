/* armcc 5.04 b82 matched TU. */
/* FUN_00386160 (0x386160): speeds up and falls slower, and removes itself when its timer runs out. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk386160 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD08];
    /* 0xF00 */ s16 timer;
} Unk386160;

extern "C" {

void FUN_00386160(Unk386160* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 150.0f, 4.0f);
    self->actor.velocity.y *= 0.95f;
    Actor_MoveWithGravity(&self->actor);
    if (self->timer > 0) {
        self->timer--;
    } else {
        Actor_Kill(&self->actor);
    }
}
}
