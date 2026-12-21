/* Setters of an object whose class has no header (0x1B5EF8 and 0x5D912C call them): each stores a float and, when it
 * changed, sets a bit in the halfword at +0x20: FUN_001c24cc (0x1C24CC) +0x28 and bit 4, FUN_001c23e0 (0x1C23E0) +0x30
 * and bit 8, FUN_001c2354 (0x1C2354) +0x34 and bit 8, FUN_001c22ec (0x1C22EC) +0x38 and bit 0x10. Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk1C22EC {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u16 flags;
    /* 0x22 */ char unk_22[0x6];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
};

extern "C" {

void FUN_001c22ec(Unk1C22EC* self, f32 value) {
    if (self->unk_38 != value) {
        self->unk_38 = value;
        self->flags |= 0x10;
    }
}

void FUN_001c2354(Unk1C22EC* self, f32 value) {
    if (self->unk_34 != value) {
        self->unk_34 = value;
        self->flags |= 8;
    }
}

void FUN_001c23e0(Unk1C22EC* self, f32 value) {
    if (self->unk_30 != value) {
        self->unk_30 = value;
        self->flags |= 8;
    }
}

void FUN_001c24cc(Unk1C22EC* self, f32 value) {
    if (self->unk_28 != value) {
        self->unk_28 = value;
        self->flags |= 4;
    }
}
}
