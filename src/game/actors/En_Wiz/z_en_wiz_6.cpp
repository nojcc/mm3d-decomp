/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c.
 * EnWiz_PostLimbDrawXlu (FUN_0029c5e8) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the matrix is the limb's own argument. 52 words off: the game's stack frame is 8 bytes
// smaller (0x29C5EC).
static void Matrix_MultZero(MtxF* mtx, Vec3f* dest) {
    CopyF32(&dest->x, &mtx->mf[0][3]);
    CopyF32(&dest->y, &mtx->mf[1][3]);
    CopyF32(&dest->z, &mtx->mf[2][3]);
}

void FUN_0029c5e8(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Vec3f staffFlamePos;
    EnWiz* self = (EnWiz*)thisx;

    Vec3f_Set(&staffFlamePos, 0.0f, 0.0f, 0.0f);

    if (self->action != EN_WIZ_ACTION_BURST_INTO_FLAMES) {
        if (limbIndex == 8) {
            staffFlamePos.x = 6000.0f;

            FUN_0021f63c(mtx, 1, 0.0f, 0.0f, 0.0f);
            FUN_00224540(&self->staffFlamePos, mtx, &staffFlamePos);
        }
    } else {
        if (self->timer == 0) {
            Vec3f flamePos;

            FUN_0021f63c(mtx, 1, 0.0f, 0.0f, 0.0f);
            FUN_00224540(&flamePos, mtx, &staffFlamePos);
            flamePos.x += Rand_CenteredFloat(4.0f);
            flamePos.y += Rand_CenteredFloat(7.0f);
            flamePos.z += Rand_CenteredFloat(5.0f);
            func_800B3030(play, &flamePos, &gZeroVec3f, &gZeroVec3f, ((Rand_ZeroFloat(1.0f) * 50.0f) + 70.0f), 10, 1,
                          11);
            SoundSource_PlaySfxAtFixedWorldPos(play, &flamePos, 10, NA_SE_EN_EXTINCT);

            if (limbIndex >= 18) {
                self->timer = 6;
            }
        }
    }

    if ((limbIndex == 0) || (limbIndex == 1) || (limbIndex == 2) || (limbIndex == 3) || (limbIndex == 5) ||
        (limbIndex == 6) || (limbIndex == 9) || (limbIndex == 11) || (limbIndex == 10) || (limbIndex == 15) ||
        (limbIndex == 18) || (limbIndex == 12)) {
        Matrix_MultZero(mtx, &self->bodyPartsPos[self->bodyPartIndex]);
        self->bodyPartIndex++;
        if (self->bodyPartIndex >= 12) {
            self->bodyPartIndex = 0;
        }
    }
}
#endif
}
