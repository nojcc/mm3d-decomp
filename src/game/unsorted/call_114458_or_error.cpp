/* armcc 5.04 b82 matched TU. */
/* FUN_0013cb38 (0x13CB38): calls FUN_00114458 on +0x18 with its arguments, FUN_001622ec when that fails, and clears the
 * word at +0x54. Written from the game's code. */
#include "global.h"

typedef struct Unk13CB38 {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ char unk_1C[0x38];
    /* 0x54 */ u32 unk_54;
} Unk13CB38;

extern "C" {

s32 FUN_00114458(u32* p, void* a, void* b, u16 c); // 0x114458
void FUN_001622ec(void);                           // 0x1622EC

void FUN_0013cb38(Unk13CB38* self, void* a, void* b, u32 c) {
    if (FUN_00114458(&self->unk_18, a, b, c) == 0) {
        FUN_001622ec();
    }
    self->unk_54 = 0;
}
}
