/* armcc 5.04 b82 matched TU. */
/* FUN_0014fc80 (0x14FC80): clears the byte at +0x978 when it is set, with two pairs of floats. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk14FC80 {
    /* 0x000 */ char unk_0[0x508];
    /* 0x508 */ f32 unk_508;
    /* 0x50C */ f32 unk_50C;
    /* 0x510 */ char unk_510[0x88];
    /* 0x598 */ f32 unk_598;
    /* 0x59C */ f32 unk_59C;
    /* 0x5A0 */ char unk_5A0[0x3D8];
    /* 0x978 */ u8 unk_978;
} Unk14FC80;

extern "C" {

void FUN_0014fc80(Unk14FC80* self) {
    if (self->unk_978) {
        self->unk_978 = 0;
        self->unk_50C = 1.0f;
        self->unk_508 = 0.0f;
        self->unk_598 = 0.0f;
        self->unk_59C = 1.0f;
    }
}
}
