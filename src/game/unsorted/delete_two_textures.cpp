/* armcc 5.04 b82 matched TU. */
/* FUN_001091ac (0x1091AC): a destructor: deletes its two textures. Written from the game's code. */
#include "global.h"

typedef struct Unk1091AC {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 textures[2];
    /* 0x0C */ char unk_0C[0x20];
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
} Unk1091AC;

extern "C" {

Unk1091AC* FUN_001091ac(Unk1091AC* self) {
    if (self->unk_31) {
        if (!(self->unk_30 && self->unk_2C != 0)) {
            FUN_0011aee8(2, self->textures);
            self->textures[1] = 0;
            self->textures[0] = 0;
        }
        self->unk_31 = 0;
    }
    return self;
}
}
