/* armcc 5.04 b82 matched TU. */
/* FUN_0020343c (0x20343C): calls FUN_0020bea8, FUN_00211734 and FUN_001dd0e0 (with 92) with itself and the word at
 * +0x20DC, and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk20343C {
    /* 0x0 */ char unk_0[0x20DC];
    /* 0x20DC */ void* unk_20DC;
} Unk20343C;

extern "C" {

void FUN_0020bea8(Unk20343C* self, void* p);            // 0x20BEA8
void FUN_00211734(Unk20343C* self, void* p);            // 0x211734
void FUN_001dd0e0(Unk20343C* self, void* p, s32 value); // 0x1DD0E0

s32 FUN_0020343c(Unk20343C* self) {
    void* p = self->unk_20DC;

    FUN_0020bea8(self, p);
    FUN_00211734(self, p);
    FUN_001dd0e0(self, p, 92);
    return 1;
}
}
