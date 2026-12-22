/* armcc 5.04 b82 matched TU. */
/* FUN_00565ae8 (0x565AE8): sets the word at +0x7C4 to the one at +0x7C8 when the halfword at +0x11E is zero. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk565AE8 {
    /* 0x0 */ char unk_0[0x11E];
    /* 0x11E */ u16 unk_11E;
    /* 0x120 */ char unk_120[0x6A4];
    /* 0x7C4 */ u32 unk_7C4;
    /* 0x7C8 */ u32 unk_7C8;
} Unk565AE8;

extern "C" {

void FUN_00565ae8(Unk565AE8* self) {
    if (self->unk_11E == 0) {
        self->unk_7C4 = self->unk_7C8;
    }
}
}
