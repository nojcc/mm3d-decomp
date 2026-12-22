/* armcc 5.04 b82 matched TU. */
/* FUN_00367d50 (0x367D50): counts the halfword at +0xFC8 up and kills the actor once it was above 27. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk367D50 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xDD0];
    /* 0xFC8 */ s16 timer;
} Unk367D50;

extern "C" {

void FUN_00367d50(Unk367D50* self) {
    if (self->timer++ > 27) {
        Actor_Kill(&self->actor);
    }
}
}
