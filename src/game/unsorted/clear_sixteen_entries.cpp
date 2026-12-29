/* armcc 5.04 b82 matched TU. */
/* FUN_004e1938 (0x4E1938): clears a trail's elements, setting each one's state to 2, as
 * mm's EffectBlure_InitElements does. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004e1938(EffectBlure* self) {
    s32 i;

    self->numElements = 0;
    for (i = 0; i < 16; i++) {
        self->elements[i].state = 2;
        self->elements[i].p1.x = 0.0f;
        self->elements[i].p1.y = 0.0f;
        self->elements[i].p1.z = 0.0f;
        self->elements[i].p2.x = 0.0f;
        self->elements[i].p2.y = 0.0f;
        self->elements[i].p2.z = 0.0f;
        self->elements[i].timer = 0;
        self->elements[i].flags = 0;
    }
}
}
