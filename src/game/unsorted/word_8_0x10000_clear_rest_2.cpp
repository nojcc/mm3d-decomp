/* armcc 5.04 b82 matched TU. */
/* FUN_001328cc (0x1328CC): sets the word at +8 to 0x10000 and clears the rest. Written from the game's code. */
#include "global.h"

typedef struct Unk1328CC {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ char unk_1A[0x2];
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
} Unk1328CC;

extern "C" {

void FUN_001328cc(Unk1328CC* self) {
    self->unk_0C = 0;
    self->unk_08 = 0x10000;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_19 = 0;
    self->unk_04 = 0;
    self->unk_00 = 0;
    self->unk_20 = 0;
    self->unk_1C = 0;
}
}
