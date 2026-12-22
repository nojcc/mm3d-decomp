/* armcc 5.04 b82 matched TU. */
/* FUN_0019347c (0x19347C): stores two words in entry i of the arrays at +0x14 and +0x1C, then hands all three to
 * FUN_001c18fc with D_007C92B8. FUN_001cb960 (0x1CB960): clears entry i of the arrays at +0x14 and +0x1C, then hands
 * it to FUN_001c18fc with D_007C92B8. Written from the game's code. */
#include "global.h"

typedef struct Unk19347C {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u32 unk_14[2];
    /* 0x1C */ u32 unk_1C[2];
} Unk19347C;

extern "C" {

extern char D_007C92B8;
void FUN_001c18fc(void* p, s32 i, u32 a, u32 b); // 0x1C18FC

void FUN_0019347c(Unk19347C* self, s32 i, u32 a, u32 b) {
    self->unk_14[i] = a;
    self->unk_1C[i] = b;
    FUN_001c18fc(&D_007C92B8, i, a, b);
}

extern char D_007C92B8;
void FUN_001c18fc(void* p, s32 i, u32 a, u32 b); // 0x1C18FC

void FUN_001cb960(Unk19347C* self, s32 i) {
    self->unk_14[i] = 0;
    self->unk_1C[i] = 0;
    FUN_001c18fc(&D_007C92B8, i, 0, 0);
}
}
