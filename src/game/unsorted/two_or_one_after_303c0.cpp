/* armcc 5.04 b82 matched TU. */
/* FUN_00124dc8 (0x124DC8): calls FUN_0016209c on +0xC and returns 2 when FUN_001303c0 returns a value other than 0,
 * else 1. Written from the game's code. */
#include "global.h"

typedef struct Unk124DC8 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ char unk_C[4];
} Unk124DC8;

extern "C" {

void FUN_0016209c(char* arg); // 0x16209C
s32 FUN_001303c0(void);       // 0x1303C0

s32 FUN_00124dc8(Unk124DC8* self) {
    FUN_0016209c(self->unk_C);
    return FUN_001303c0() ? 2 : 1;
}
}
