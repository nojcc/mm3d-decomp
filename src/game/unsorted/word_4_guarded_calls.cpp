/* armcc 5.04 b82 matched TU. */
/* FUN_0060cc2c (0x60CC2C): returns 0 when the word at +4 is 0, and otherwise runs FUN_0060ccc8 on +4 with its
 * argument and returns 1. FUN_0060cc50 (0x60CC50): returns 0 when the word at +4 is 0, and otherwise the word
 * FUN_001d1dfc returns the address of for the word at +8. FUN_0060cc74 (0x60CC74): returns 0 when the word at +4 is
 * 0, and otherwise runs FUN_0060cdbc on +4 with its arguments and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk60CC2C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
} Unk60CC2C;

typedef struct Unk60CC50 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ void* unk_8;
} Unk60CC50;

extern "C" {

void FUN_0060ccc8(void** p, void* arg); // 0x60CCC8

s32 FUN_0060cc2c(Unk60CC2C* self, void* arg) {
    if (self->unk_4 == NULL) {
        return 0;
    }
    FUN_0060ccc8(&self->unk_4, arg);
    return 1;
}

u32* FUN_001d1dfc(void* p); // 0x1D1DFC

u32 FUN_0060cc50(Unk60CC50* self) {
    if (self->unk_4 == NULL) {
        return 0;
    }
    return *FUN_001d1dfc(self->unk_8);
}

void FUN_0060cdbc(void** p, void* a, void* b, void* c); // 0x60CDBC

s32 FUN_0060cc74(Unk60CC2C* self, void* a, void* b, void* c) {
    if (self->unk_4 == NULL) {
        return 0;
    }
    FUN_0060cdbc(&self->unk_4, a, b, c);
    return 1;
}
}
