/* armcc 5.04 b82 matched TU. */
/* FUN_0061bb48 (0x61BB48): returns the float at +0x128 while bit 0x100 of the halfword at +0x160 is set, else -32000.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk61BB48 {
    /* 0x000 */ char unk_000[0x128];
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ char unk_12C[0x34];
    /* 0x160 */ u16 unk_160;
} Unk61BB48;

extern "C" {

f32 FUN_0061bb48(Unk61BB48* self) {
    return (self->unk_160 & 0x100) ? self->unk_128 : -32000.0f;
}
}
