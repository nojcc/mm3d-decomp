/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_skin_matrix.c.
 * FUN_001e43a0 (0x1E43A0), mm's SkinMatrix_SetScaleRotateYRPTranslate, on MM3D's three-row matrices. MM3D's: the turns
 * about the axes are made by FUN_0022d578 and multiplied by FUN_0021b640. The two
 * helpers take a vector where mm's take three floats, and fill the rows in order. CopyF32 copies a float where the game
 * loads and stores it through a core register. */
#include "global.h"
#include "grezzo/class_0063c030.h"

#ifdef NON_MATCHING
// mm's SkinMatrix_SetTranslate and SkinMatrix_SetScale (src/code/z_skin_matrix.c), on MM3D's three-row matrices. The
// game copies the translation through core registers.
static inline void SkinMatrix_SetTranslate(MtxF* mf, const Vec3f* t) {
    mf->mf[0][0] = 1.0f;
    mf->mf[0][1] = 0.0f;
    mf->mf[0][2] = 0.0f;
    CopyF32(&mf->mf[0][3], &t->x);
    mf->mf[1][0] = 0.0f;
    mf->mf[1][1] = 1.0f;
    mf->mf[1][2] = 0.0f;
    CopyF32(&mf->mf[1][3], &t->y);
    mf->mf[2][0] = 0.0f;
    mf->mf[2][1] = 0.0f;
    mf->mf[2][2] = 1.0f;
    CopyF32(&mf->mf[2][3], &t->z);
}

static inline void SkinMatrix_SetScale(MtxF* mf, const Vec3f* s) {
    mf->mf[0][0] = s->x;
    mf->mf[0][1] = 0.0f;
    mf->mf[0][2] = 0.0f;
    mf->mf[0][3] = 0.0f;
    mf->mf[1][0] = 0.0f;
    mf->mf[1][1] = s->y;
    mf->mf[1][2] = 0.0f;
    mf->mf[1][3] = 0.0f;
    mf->mf[2][0] = 0.0f;
    mf->mf[2][1] = 0.0f;
    mf->mf[2][2] = s->z;
    mf->mf[2][3] = 0.0f;
}

extern "C" {

// About 55 words off: the game stores the first matrix's zeros from a core register.
void FUN_001e43a0(MtxF* mf, f32 scaleX, f32 scaleY, f32 scaleZ, s16 rotX, s16 rotY, s16 rotZ, f32 x, f32 y, f32 z) {
    MtxF scale;
    MtxF rot;
    MtxF mtxX;
    MtxF mtxY;
    MtxF mtxZ;
    Vec3f vec;

    Vec3f_Set(&vec, x, y, z);
    SkinMatrix_SetTranslate(mf, &vec);

    Vec3f_Set(&vec, 1.0f, 0.0f, 0.0f);
    FUN_0022d578(&mtxX, &vec, BINANG_TO_RAD(rotX));
    Vec3f_Set(&vec, 0.0f, 1.0f, 0.0f);
    FUN_0022d578(&mtxY, &vec, BINANG_TO_RAD(rotY));
    Vec3f_Set(&vec, 0.0f, 0.0f, 1.0f);
    FUN_0022d578(&mtxZ, &vec, BINANG_TO_RAD(rotZ));
    FUN_0021b640(&rot, &mtxY, &mtxX);
    FUN_0021b640(&rot, &rot, &mtxZ);

    FUN_0021b640(&rot, mf, &rot);
    Vec3f_Set(&vec, scaleX, scaleY, scaleZ);
    SkinMatrix_SetScale(&scale, &vec);
    FUN_0021b640(mf, &rot, &scale);
}
}
#endif
