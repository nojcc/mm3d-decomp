/* armcc 5.04 b82 matched TU. */
/* FUN_00155b9c (0x155B9C): starts the player's two filters over the buffer. Written from the game's code. */
#include "global.h"

typedef struct Unk155B9C {
    /* 0x000 */ char unk_000[0x34];
    /* 0x034 */ char unk_034[4];
    /* 0x038 */ char unk_038[0x7C];
    /* 0x0B4 */ char unk_0B4[4];
    /* 0x0B8 */ char unk_0B8[0x30];
    /* 0x0E8 */ char unk_0E8[4];
    /* 0x0EC */ char unk_0EC[0x80];
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ u32 unk_170;
    /* 0x174 */ u32 unk_174;
    /* 0x178 */ char unk_178[0x4];
    /* 0x17C */ void* unk_17C;
    /* 0x180 */ u32 unk_180;
    /* 0x184 */ u32 unk_184;
    /* 0x188 */ u32 unk_188;
    /* 0x18C */ u8 unk_18C;
    /* 0x18D */ u8 unk_18D;
} Unk155B9C;

extern "C" {

void FUN_00155b9c(Unk155B9C* self, void* buffer, u32 size) {
    self->unk_16C = 0;
    self->unk_170 = 0;
    self->unk_174 = 0;
    self->unk_184 = 0;
    self->unk_188 = 0;
    self->unk_18C = 0;
    self->unk_17C = buffer;
    self->unk_180 = size / 4;
    FUN_0014952c(self, self->unk_034, 32);
    FUN_0014952c(self->unk_0B4, self->unk_0E8, 33);
    self->unk_18D = 1;
}
}
