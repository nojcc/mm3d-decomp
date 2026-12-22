/* armcc 5.04 b82 matched TU. */
/* FUN_001350c8 (0x1350C8): frees the buffer at +0xC into the heap at +0x14, when there is one, and clears the words at
 * +4 to +0x14. Written from the game's code. */
#include "global.h"

typedef struct Unk1350C8 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ void* unk_C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ void* unk_14;
} Unk1350C8;

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_001350c8(Unk1350C8* self) {
    if (self->unk_C != NULL) {
        FUN_001dace8(self->unk_14, self->unk_C);
    }
    self->unk_4 = 0;
    self->unk_8 = 0;
    self->unk_C = NULL;
    self->unk_10 = 0;
    self->unk_14 = NULL;
}
}
