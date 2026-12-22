/* armcc 5.04 b82 matched TU. */
/* FUN_00165378 (0x165378): stores its argument at +4 and what FUN_001804e0 returns for it at +0x10C, then sets up the
 * critical section at +0x110. Written from the game's code. */
#include "global.h"

typedef struct Unk165378 {
    /* 0x000 */ char unk_000[0x4];
    /* 0x004 */ void* unk_004;
    /* 0x008 */ char unk_008[0x104];
    /* 0x10C */ u32 unk_10C;
    /* 0x110 */ OsCriticalSection cs;
} Unk165378;

extern "C" {

u32 FUN_001804e0(void* arg);              // 0x1804E0
void FUN_0013c6ac(OsCriticalSection* cs); // 0x13C6AC

void FUN_00165378(Unk165378* self, void* arg) {
    self->unk_004 = arg;
    self->unk_10C = FUN_001804e0(arg);
    FUN_0013c6ac(&self->cs);
}
}
