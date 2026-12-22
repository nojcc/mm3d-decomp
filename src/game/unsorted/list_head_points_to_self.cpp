/* armcc 5.04 b82 matched TU. */
/* FUN_001986a0 (0x1986A0): hands its first word to FUN_001bb0d0, then points the words at +0, +0xC, +0x14 and +0x18 at
 * +4 and clears +0x1C. Written from the game's code. */
#include "global.h"

typedef struct Unk1986A0 Unk1986A0;

struct Unk1986A0 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ char unk_8[0x4];
    /* 0xC */ void* unk_C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ void* unk_14;
    /* 0x18 */ void* unk_18;
    /* 0x1C */ u32 unk_1C;
};

extern "C" {

void FUN_001bb0d0(Unk1986A0* self, void* node); // 0x1BB0D0

void FUN_001986a0(Unk1986A0* self) {
    FUN_001bb0d0(self, self->unk_0);
    self->unk_C = &self->unk_4;
    self->unk_0 = &self->unk_4;
    self->unk_18 = &self->unk_4;
    self->unk_1C = 0;
    self->unk_14 = &self->unk_4;
}
}
