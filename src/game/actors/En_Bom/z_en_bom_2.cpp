/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom/z_en_bom.c.
 * The powder keg's fuse, mm's EnBom_DrawKeg, one segment to a limb: EnBom_Draw (0x391850) passes these two to
 * SkelAnime_DrawOpa. `this` is `self`. MM3D's: a segment burns for 60 of the timer (0x3E3034), or 360 when unk_A56 is
 * set (0x374F74), where mm has 240; it is turned about Y, then X, where mm calls Matrix_RotateZYX; unk_18 scales its x;
 * the limbs past the fuse are scaled to nothing. */
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

#ifdef NON_MATCHING
// 29 words off: the game calls FUN_0021d250 and returns, three times (0x3E30AC, 0x3E30E8, 0x3E3104), where armcc makes
// tail calls.
void FUN_003e3024(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBom* self = (EnBom*)thisx;
    s32 temp_s5 = (self->timer / 60) + 1;
    PowderKegFuseSegment* fuseSegmentPtr;

    if (temp_s5 > ARRAY_COUNT(D_00799E18)) {
        temp_s5 = ARRAY_COUNT(D_00799E18);
    }
    fuseSegmentPtr = &D_00799E18[limbIndex];

    if (limbIndex < temp_s5) {
        FUN_0021f63c(mtx, MTXMODE_NEW, fuseSegmentPtr->pos.x, fuseSegmentPtr->pos.y, fuseSegmentPtr->pos.z);
        FUN_003e2f04(mtx, fuseSegmentPtr->rotY, MTXMODE_APPLY);
        FUN_003e2df0(mtx, fuseSegmentPtr->rotX, MTXMODE_APPLY);
        FUN_0021d250(mtx, MTXMODE_APPLY, fuseSegmentPtr->unk_18 * 0.01f, 0.01f, 0.01f);
    } else if (limbIndex < ARRAY_COUNT(D_00799E18)) {
        FUN_0021f63c(mtx, MTXMODE_NEW, fuseSegmentPtr->pos.x, fuseSegmentPtr->pos.y, fuseSegmentPtr->pos.z);
        FUN_0021d250(mtx, MTXMODE_APPLY, 0.0f, 0.0f, 0.0f);
    } else {
        FUN_0021d250(mtx, MTXMODE_NEW, 0.0f, 0.0f, 0.0f);
    }
}

// 29 words off: as FUN_003e3024 (0x374FEC, 0x375028, 0x375044).
void FUN_00374f64(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnBom* self = (EnBom*)thisx;
    s32 temp_s5 = (self->timer / 360) + 1;
    PowderKegFuseSegment* fuseSegmentPtr;

    if (temp_s5 > ARRAY_COUNT(D_00799E18)) {
        temp_s5 = ARRAY_COUNT(D_00799E18);
    }
    fuseSegmentPtr = &D_00799E18[limbIndex];

    if (limbIndex < temp_s5) {
        FUN_0021f63c(mtx, MTXMODE_NEW, fuseSegmentPtr->pos.x, fuseSegmentPtr->pos.y, fuseSegmentPtr->pos.z);
        FUN_003e2f04(mtx, fuseSegmentPtr->rotY, MTXMODE_APPLY);
        FUN_003e2df0(mtx, fuseSegmentPtr->rotX, MTXMODE_APPLY);
        FUN_0021d250(mtx, MTXMODE_APPLY, fuseSegmentPtr->unk_18 * 0.01f, 0.01f, 0.01f);
    } else if (limbIndex < ARRAY_COUNT(D_00799E18)) {
        FUN_0021f63c(mtx, MTXMODE_NEW, fuseSegmentPtr->pos.x, fuseSegmentPtr->pos.y, fuseSegmentPtr->pos.z);
        FUN_0021d250(mtx, MTXMODE_APPLY, 0.0f, 0.0f, 0.0f);
    } else {
        FUN_0021d250(mtx, MTXMODE_NEW, 0.0f, 0.0f, 0.0f);
    }
}
#endif
}
