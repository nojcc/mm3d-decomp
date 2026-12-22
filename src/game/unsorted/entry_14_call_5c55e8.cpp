/* armcc 5.04 b82 matched TU. */
/* FUN_005c51b0 (0x5C51B0): calls FUN_005c55e8 with entry i of the array at +0x14, when it is set, with 0 and -1.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5C51B0 {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ void** unk_14;
} Unk5C51B0;

extern "C" {

void FUN_005c55e8(void* p, s32 a, s32 b); // 0x5C55E8

void FUN_005c51b0(Unk5C51B0* self, s32 i) {
    if (self->unk_14[i] != NULL) {
        FUN_005c55e8(self->unk_14[i], 0, -1);
    }
}
}
