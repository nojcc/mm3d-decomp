/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * FUN_003ef0cc (0x3EF0CC) is mm's EnThiefbird_PostLimbDraw, the limb callback of the draw at 0x4A5A40. `this` is
 * `self`. MM3D's: the held item is a model, drawn with a copy of the limb's matrix that is moved, turned and scaled by
 * tables picked with unk_920 (0x3EF0F8 to 0x3EF2AC), and it is tested again before it is drawn (0x3EF290); mm's
 * billboarded display list is not here; and the limbs are numbered differently (0x3EF0F0, 0x685EBC).
 * CopyF32, in Matrix_MultZero, copies a float where the game's bytes copy it through a core register (CONTRIBUTING
 * section 6). */
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

static s8 sLimbToBodyParts[16] = {
    EN_THIEFBIRD_BODYPART_0,
    BODYPART_NONE,
    EN_THIEFBIRD_BODYPART_10,
    BODYPART_NONE,
    BODYPART_NONE,
    BODYPART_NONE,
    EN_THIEFBIRD_BODYPART_9,
    BODYPART_NONE,
    EN_THIEFBIRD_BODYPART_7,
    EN_THIEFBIRD_BODYPART_8,
    BODYPART_NONE,
    EN_THIEFBIRD_BODYPART_1,
    EN_THIEFBIRD_BODYPART_3,
    BODYPART_NONE,
    EN_THIEFBIRD_BODYPART_2,
    EN_THIEFBIRD_BODYPART_5,
};

extern "C" {

void FUN_003ef0cc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static s16 DAT_00685ecc[5] = { -500, 0, 0, 0, -14 };
    static s16 DAT_00685ed6[5] = { 0, 0, 8192, 8192, 8192 };
    static s16 DAT_00685ee0[5] = { 16384, 22209, -8192, -8192, -8192 };
    static f32 DAT_00685eec[5] = { 30.0f, 50.0f, 60.0f, 70.0f, 120.0f };
    EnThiefbird* self = (EnThiefbird*)thisx;
    s8 bodyPartIndex;

    Collider_UpdateSpheres(limbIndex, &self->collider, mtx);

    if ((limbIndex == TAKKURI_LIMB_STOLEN_ITEM) && (self->unk_904 != NULL)) {
        Mtx34 itemMtx(*mtx);

        Mtx_Translate(&itemMtx, 0.0f, DAT_00685ecc[self->unk_920], 0.0f);
        Mtx_RotateYSInline(&itemMtx, DAT_00685ed6[self->unk_920], MTXMODE_APPLY);
        FUN_0022ae28(&itemMtx, MTXMODE_APPLY, BINANG_TO_RAD(DAT_00685ee0[self->unk_920]));
        Mtx_Scale(&itemMtx, DAT_00685eec[self->unk_920], DAT_00685eec[self->unk_920], DAT_00685eec[self->unk_920]);

        if (self->unk_904 != NULL) {
            FUN_001fe898(self->unk_904, &itemMtx);
            FUN_0020a898(self->unk_904, 0);
        }
    }

    bodyPartIndex = sLimbToBodyParts[limbIndex];
    if (bodyPartIndex != BODYPART_NONE) {
        if (bodyPartIndex == EN_THIEFBIRD_BODYPART_9) {
            Mtx_MultVecX(mtx, 1000.0f, &self->bodyPartsPos[bodyPartIndex]);
        } else {
            Matrix_MultZero(mtx, &self->bodyPartsPos[bodyPartIndex]);
            if ((bodyPartIndex == EN_THIEFBIRD_BODYPART_3) || (bodyPartIndex == EN_THIEFBIRD_BODYPART_5)) {
                Mtx_MultVecX(mtx, 2000.0f, &self->bodyPartsPos[bodyPartIndex + 1]);
            }
        }
    }
}
}
