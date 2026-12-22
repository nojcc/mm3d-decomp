/* armcc 5.04 b82 matched TU. */
/* FUN_001c6228 (0x1C6228): stores its two arguments in the words at +0x10F4 and +0x10F8. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1C6228 {
    /* 0x0000 */ char unk_0000[0x10F4];
    /* 0x10F4 */ u32 unk_10F4;
    /* 0x10F8 */ u32 unk_10F8;
} Unk1C6228;

extern "C" {

void FUN_001c6228(Unk1C6228* self, u32 arg1, u32 arg2) {
    self->unk_10F4 = arg1;
    self->unk_10F8 = arg2;
}
}
