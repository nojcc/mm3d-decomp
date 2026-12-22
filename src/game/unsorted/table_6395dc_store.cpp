/* armcc 5.04 b82 matched TU. */
/* FUN_005d44e0 (0x5D44E0): sets the word at +0x10 to word N of the table at 0x6395DC. Written from the game's code. */
#include "global.h"

typedef struct Unk5D44E0 {
    /* 0x0 */ char unk_0[0x10];
    /* 0x10 */ u32 unk_10;
} Unk5D44E0;

extern "C" {

extern u32 D_006395DC[];

void FUN_005d44e0(Unk5D44E0* self, s32 index) {
    self->unk_10 = D_006395DC[index];
}
}
