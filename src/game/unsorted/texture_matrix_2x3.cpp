/* armcc 5.04 b82 matched TU. */
/* FUN_00159948 (0x159948): a 3x4 matrix times a translation and a scale of its first two columns; the third is copied
 * through a core register, with CopyF32.
 * FUN_0015ad0c (0x15AD0C): the same with the object's own translation and scale, at +0x14 and +0x20.
 * FUN_00159a54 (0x159A54): a texture's 2x3 matrix from an offset, a scale and a 3x3 matrix. FUN_0015ae18 (0x15AE18):
 * a texture's 2x3 matrix from its own offset and scale and a matrix. Written from the game's code. */
#include "global.h"

typedef struct Unk15AE18 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ f32 unk_14[3]; // the 3x4 matrix's translation
    /* 0x20 */ f32 unk_20[2]; // and scale
    /* 0x28 */ f32 offset[2];
    /* 0x30 */ f32 scale[2];
} Unk15AE18;

extern "C" {

void FUN_00159948(f32* dest, const f32* offset, const f32* scale, const f32* mtx) {
    dest[0] = mtx[0] * scale[0];
    dest[1] = mtx[1] * scale[1];
    CopyF32(&dest[2], &mtx[2]);
    dest[3] = mtx[0] * offset[0] + mtx[1] * offset[1] + mtx[2] * offset[2] + mtx[3];
    dest[4] = mtx[4] * scale[0];
    dest[5] = mtx[5] * scale[1];
    CopyF32(&dest[6], &mtx[6]);
    dest[7] = mtx[4] * offset[0] + mtx[5] * offset[1] + mtx[6] * offset[2] + mtx[7];
    dest[8] = mtx[8] * scale[0];
    dest[9] = mtx[9] * scale[1];
    CopyF32(&dest[10], &mtx[10]);
    dest[11] = mtx[8] * offset[0] + mtx[9] * offset[1] + mtx[10] * offset[2] + mtx[11];
}

void FUN_00159a54(f32* dest, const f32* offset, const f32* scale, const f32* mtx) {
    dest[0] = mtx[0] * scale[0];
    dest[1] = mtx[1] * scale[1];
    dest[2] = mtx[0] * offset[0] + mtx[1] * offset[1] + mtx[2];
    dest[3] = mtx[3] * scale[0];
    dest[4] = mtx[4] * scale[1];
    dest[5] = mtx[3] * offset[0] + mtx[4] * offset[1] + mtx[5];
}

void FUN_0015ad0c(Unk15AE18* self, f32* dest, const f32* mtx) {
    dest[0] = mtx[0] * self->unk_20[0];
    dest[1] = mtx[1] * self->unk_20[1];
    CopyF32(&dest[2], &mtx[2]);
    dest[3] = mtx[0] * self->unk_14[0] + mtx[1] * self->unk_14[1] + mtx[2] * self->unk_14[2] + mtx[3];
    dest[4] = mtx[4] * self->unk_20[0];
    dest[5] = mtx[5] * self->unk_20[1];
    CopyF32(&dest[6], &mtx[6]);
    dest[7] = mtx[4] * self->unk_14[0] + mtx[5] * self->unk_14[1] + mtx[6] * self->unk_14[2] + mtx[7];
    dest[8] = mtx[8] * self->unk_20[0];
    dest[9] = mtx[9] * self->unk_20[1];
    CopyF32(&dest[10], &mtx[10]);
    dest[11] = mtx[8] * self->unk_14[0] + mtx[9] * self->unk_14[1] + mtx[10] * self->unk_14[2] + mtx[11];
}

void FUN_0015ae18(Unk15AE18* self, f32* dest, const f32* mtx) {
    dest[0] = mtx[0] * self->scale[0];
    dest[1] = mtx[1] * self->scale[1];
    dest[2] = mtx[0] * self->offset[0] + mtx[1] * self->offset[1] + mtx[2];
    dest[3] = mtx[3] * self->scale[0];
    dest[4] = mtx[4] * self->scale[1];
    dest[5] = mtx[3] * self->offset[0] + mtx[4] * self->offset[1] + mtx[5];
}
}
