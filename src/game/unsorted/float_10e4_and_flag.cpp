/* armcc 5.04 b82 matched TU. */
/* FUN_001f59d0 (0x1F59D0): sets the float at +0x10E4 to 0.159f and a bit of the byte at +0x10F0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1F59D0 {
    /* 0x0000 */ char unk_0000[0x10E4];
    /* 0x10E4 */ f32 unk_10E4;
    /* 0x10E8 */ char unk_10E8[0x8];
    /* 0x10F0 */ u8 unk_10F0;
} Unk1F59D0;

extern "C" {

void FUN_001f59d0(Unk1F59D0* self) {
    self->unk_10E4 = 0.159f;
    self->unk_10F0 |= 2;
}
}
