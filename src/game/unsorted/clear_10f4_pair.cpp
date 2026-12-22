/* armcc 5.04 b82 matched TU. */
/* FUN_001c6238 (0x1C6238): clears the words at +0x10F4 and +0x10F8 when they hold its two arguments. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1C6238 {
    /* 0x0 */ char unk_0[0x10F4];
    /* 0x10F4 */ u32 unk_10F4;
    /* 0x10F8 */ u32 unk_10F8;
} Unk1C6238;

extern "C" {

void FUN_001c6238(Unk1C6238* self, u32 arg1, u32 arg2) {
    if (self->unk_10F4 == arg1 && self->unk_10F8 == arg2) {
        self->unk_10F4 = 0;
        self->unk_10F8 = 0;
    }
}
}
