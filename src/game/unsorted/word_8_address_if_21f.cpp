/* armcc 5.04 b82 matched TU. */
/* FUN_0060eab0 (0x60EAB0): the address +8 of its argument when the word at +4 is 0x21F, else NULL. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk60EAB0 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk60EAB0;

extern "C" {

u32* FUN_0060eab0(Unk60EAB0* self) {
    if (self->unk_4 != 0x21F) {
        return NULL;
    }
    return &self->unk_8;
}
}
