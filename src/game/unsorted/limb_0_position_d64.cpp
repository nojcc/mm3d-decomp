/* armcc 5.04 b82 matched TU. */
/* FUN_002bba18 (0x2BBA18): a limb callback that keeps the first limb's position at +0xD64. Written from the game's
 * code. CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

typedef struct Unk2BBA18 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB6C];
    /* 0xD64 */ Vec3f unk_D64;
} Unk2BBA18;

static inline void MtxF_GetPos(MtxF* mtx, Vec3f* dest) {
    CopyF32(&dest->x, &mtx->mf[0][3]);
    CopyF32(&dest->y, &mtx->mf[1][3]);
    CopyF32(&dest->z, &mtx->mf[2][3]);
}

extern "C" {

void FUN_002bba18(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 0) {
        MtxF_GetPos(mtx, &((Unk2BBA18*)thisx)->unk_D64);
    }
}
}
