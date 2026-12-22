/* armcc 5.04 b82 matched TU. */
/* FUN_00110280 (0x110280): steps the part at +0x148 with FUN_001421c8 and, once the count at +0x1A0 reaches the one at
 * +0x14C, clears the byte at +0x13C and sets the next step to FUN_001102c0 with 0x150. Written from the game's code. */
#include "global.h"

typedef struct Unk110280 {
    /* 0x000 */ char unk_000[0x104];
    /* 0x104 */ void (*unk_104)(struct Unk110280* self);
    /* 0x108 */ void (*unk_108)(struct Unk110280* self);
    /* 0x10C */ void (*unk_10C)(struct Unk110280* self);
    /* 0x110 */ u32 unk_110;
    /* 0x114 */ char unk_114[0x28];
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ char unk_13D[0xB];
    /* 0x148 */ char unk_148[0x4];
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ char unk_150[0x50];
    /* 0x1A0 */ s32 unk_1A0;
} Unk110280;

extern "C" {

void FUN_001421c8(char* p);         // 0x1421C8
void FUN_001102c0(Unk110280* self); // 0x1102C0

void FUN_00110280(Unk110280* self) {
    FUN_001421c8(self->unk_148);
    if (self->unk_1A0 >= self->unk_14C) {
        self->unk_13C = 0;
        self->unk_10C = FUN_001102c0;
        self->unk_110 = 0x150;
    }
}
}
