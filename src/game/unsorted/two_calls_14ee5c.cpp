/* armcc 5.04 b82 matched TU. */
/* FUN_0014ee28 (0x14EE28): calls FUN_00167c8c on +0xCB1C and FUN_001421c8 on +0xCAC0, then FUN_0014ee5c with 1 and with
 * 0. Written from the game's code. */
#include "global.h"
#include "unk_157d20.h"

typedef struct Unk14EE28 {
    /* 0x0000 */ char unk_0000[0xCAC0];
    /* 0xCAC0 */ char unk_CAC0[0x5C];
    /* 0xCB1C */ Unk157D20 unk_CB1C;
} Unk14EE28; // PlayState, whose header has no field at either

extern "C" {

void FUN_0014ee5c(s32 value); // 0x14EE5C

void FUN_0014ee28(Unk14EE28* self) {
    FUN_00167c8c(&self->unk_CB1C);
    FUN_001421c8(self->unk_CAC0);
    FUN_0014ee5c(1);
    FUN_0014ee5c(0);
}
}
