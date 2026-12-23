/* armcc 5.04 b82 matched TU. */
/* FUN_00241174 (0x241174): sets the byte at +0x63 to 1, or 2 when the one before it is over 1, and clears the float at
 * +0x40. Written from the game's code. */
#include "global.h"

typedef struct Unk241174 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ char unk_44[0x1E];
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
} Unk241174;

extern "C" {

void FUN_00241174(Unk241174* self) {
    self->unk_63 = (self->unk_62 <= 1) ? 1 : 2;
    self->unk_40 = 0.0f;
}
}
