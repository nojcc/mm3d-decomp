/* armcc 5.04 b82 matched TU. */
/* FUN_00155534 (0x155534): frees the object at +4 (its low bit a flag) with FUN_001515dc and clears it, calling
 * FUN_001622ec first when the flag is set. Written from the game's code. */
#include "global.h"

typedef struct Unk155534 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk155534;

extern "C" {

void FUN_001622ec(void);      // 0x1622EC
void FUN_001515dc(void* obj); // 0x1515DC

void FUN_00155534(Unk155534* self) {
    if (self->unk_4 & ~1) {
        if (self->unk_4 & 1) {
            FUN_001622ec();
        }
        FUN_001515dc((void*)(self->unk_4 & ~1));
        self->unk_4 = 0;
    }
}
}
