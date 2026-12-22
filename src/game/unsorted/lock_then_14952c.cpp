/* armcc 5.04 b82 matched TU. */
/* FUN_00149508 (0x149508): calls FUN_0013c6ac on the critical section at +0x2C, then FUN_0014952c with +0x38, +0x6C
 * and 32. Written from the game's code. */
#include "global.h"

typedef struct Unk149508 {
    /* 0x0 */ char unk_0[0x2C];
    /* 0x2C */ OsCriticalSection cs;
} Unk149508;

extern "C" {

void FUN_0013c6ac(OsCriticalSection* cs);      // 0x13C6AC
void FUN_0014952c(void* a, void* b, s32 size); // 0x14952C

void FUN_00149508(Unk149508* self) {
    FUN_0013c6ac(&self->cs);
    FUN_0014952c((u8*)self + 0x38, (u8*)self + 0x6C, 32);
}
}
