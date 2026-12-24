/* armcc 5.04 b82 matched TU. */
/* FUN_005d630c (0x5D630C): clears the object. Written from the game's code. */
#include "global.h"

typedef struct Unk5D630C {
    /* 0x000 */ char unk_000[0x3C];
    /* 0x03C */ s32 unk_03C;
    /* 0x040 */ s32 unk_040;
    /* 0x044 */ s32 unk_044;
    /* 0x048 */ char unk_048[0x4];
    /* 0x04C */ s32 unk_04C;
    /* 0x050 */ s32 unk_050;
    /* 0x054 */ u8 unk_054;
    /* 0x055 */ u8 unk_055;
    /* 0x056 */ char unk_056[0xA42];
    /* 0xA98 */ u8 unk_A98;
    /* 0xA99 */ char unk_A99[0x193];
    /* 0xC2C */ s32 unk_C2C;
    /* 0xC30 */ s32 unk_C30;
} Unk5D630C;

extern "C" {

void FUN_005d630c(Unk5D630C* self) {
    FUN_005d69cc(self);
    self->unk_03C = 0;
    self->unk_040 = -1;
    self->unk_044 = 0;
    self->unk_04C = 0;
    self->unk_050 = 0;
    self->unk_054 = 0;
    self->unk_055 = 0;
    self->unk_A98 = 3;
    self->unk_C2C = 0;
    self->unk_C30 = 0;
}
}
