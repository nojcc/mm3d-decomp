/* armcc 5.04 b82 matched TU. */
/* Two readers of the object a model keeps at +0x17C, which FUN_001e4adc (src/game/unsorted/model_material.cpp) reads
 * a colour from: FUN_0061081c tests bit `bit` of its flag byte at +0x6C; FUN_00610830 copies colour `index` of the
 * 0x10-byte colours from +0x8; FUN_001e884c sets one of the flag byte's four low bits and
 * FUN_001fd5e8 clears one. Written from the game's code;
 * no assert string names the file.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

struct Unk61081C {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Color_RGBAf colors[6];
    /* 0x68 */ char unk_68[0x4];
    /* 0x6C */ u8 flags;
};

extern "C" {

void FUN_001e884c(Unk61081C* self, s32 bit) {
    if (bit < 4) {
        self->flags |= 1 << bit;
    }
}

void FUN_001fd5e8(Unk61081C* self, s32 bit) {
    if (bit < 4) {
        self->flags &= ~(1 << bit);
    }
}

bool FUN_0061081c(Unk61081C* self, s32 bit) {
    return (self->flags & (1 << bit)) != 0;
}

void FUN_00610830(Unk61081C* self, s32 index, Color_RGBAf* out) {
    CopyF32(&out->r, &self->colors[index].r);
    CopyF32(&out->g, &self->colors[index].g);
    CopyF32(&out->b, &self->colors[index].b);
    CopyF32(&out->a, &self->colors[index].a);
}
}
