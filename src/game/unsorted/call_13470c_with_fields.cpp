/* armcc 5.04 b82 matched TU. */
/* FUN_00126100 (0x126100): calls FUN_0013470c with +8, the words at +0x1C and +0x20, itself and its argument. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk126100 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
    /* 0xC */ char unk_C[0x10];
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
} Unk126100;

extern "C" {

void FUN_0013470c(void* a, u32 b, u32 c, void* d, u32 e); // 0x13470C

void FUN_00126100(Unk126100* self, u32 arg) {
    FUN_0013470c(&self->unk_8, self->unk_1C, self->unk_20, self, arg);
}
}
