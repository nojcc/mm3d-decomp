/* armcc 5.04 b82 matched TU. */
/* FUN_0021b614 (0x21B614): clears the bits of its second argument in the halfword at +0x170 and returns 1. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk21B614 {
    /* 0x0 */ char unk_0[0x170];
    /* 0x170 */ u16 unk_170;
} Unk21B614;

extern "C" {

s32 FUN_0021b614(Unk21B614* self, u16 bits) {
    self->unk_170 &= ~bits;
    return 1;
}
}
