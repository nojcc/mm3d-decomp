/* armcc 5.04 b82 matched TU. */
/* FUN_004c1028 (0x4C1028): sets the bits of its second argument in the word at +0x15FC. FUN_004de2e8 (0x4DE2E8):
 * clears the bits of its second argument in the word at +0x15FC. Written from the game's code. */
#include "global.h"

typedef struct Unk4C1028 {
    /* 0x0 */ char unk_0[0x15FC];
    /* 0x15FC */ u32 unk_15FC;
} Unk4C1028;

extern "C" {

void FUN_004c1028(Unk4C1028* self, u32 bits) {
    self->unk_15FC |= bits;
}

void FUN_004de2e8(Unk4C1028* self, u32 bits) {
    self->unk_15FC &= ~bits;
}
}
