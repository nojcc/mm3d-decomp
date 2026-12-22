/* armcc 5.04 b82 matched TU. */
/* FUN_0021b494 (0x21B494): the signed halfword at +0x170 masked with its second argument. Written from the game's code.
 */
#include "global.h"

typedef struct Unk21B494 {
    /* 0x0 */ char unk_0[0x170];
    /* 0x170 */ s16 unk_170;
} Unk21B494;

extern "C" {

s32 FUN_0021b494(Unk21B494* self, s32 mask) {
    return self->unk_170 & mask;
}
}
