/* armcc 5.04 b82 matched TU. */
/* FUN_004dfc30 (0x4DFC30): transforms its source point by joint jointIndex's matrix of the model at +0x44 into its
 * destination. Written from the game's code. */
#include "global.h"

typedef struct Unk4DFC30 {
    /* 0x0 */ char unk_0[0x44];
    /* 0x44 */ Model* model;
} Unk4DFC30;

extern "C" {

MtxF* FUN_00239320(Model* model, s32 jointIndex); // 0x239320

void FUN_004dfc30(Unk4DFC30* self, s32 jointIndex, Vec3f* src, Vec3f* dest) {
    FUN_00224540(dest, FUN_00239320(self->model, jointIndex), src);
}
}
