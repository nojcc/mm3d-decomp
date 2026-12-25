/* armcc 5.04 b82 matched TU. */
/* Four functions on a model's material (ModelMaterial, include/z3Dactor.h): FUN_0061081c tests bit `bit` of unk_06C;
 * FUN_00610830 copies constant colour `index`; FUN_001e884c sets one of unk_06C's four low bits and FUN_001fd5e8 clears
 * one. Written from the game's code;
 * no assert string names the file.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

void FUN_001e884c(ModelMaterial* self, s32 bit) {
    if (bit < 4) {
        self->unk_06C |= 1 << bit;
    }
}

void FUN_001fd5e8(ModelMaterial* self, s32 bit) {
    if (bit < 4) {
        self->unk_06C &= ~(1 << bit);
    }
}

bool FUN_0061081c(ModelMaterial* self, s32 bit) {
    return (self->unk_06C & (1 << bit)) != 0;
}

void FUN_00610830(ModelMaterial* self, s32 index, Color_RGBAf* out) {
    CopyF32(&out->r, &self->colors[index].r);
    CopyF32(&out->g, &self->colors[index].g);
    CopyF32(&out->b, &self->colors[index].b);
    CopyF32(&out->a, &self->colors[index].a);
}
}
