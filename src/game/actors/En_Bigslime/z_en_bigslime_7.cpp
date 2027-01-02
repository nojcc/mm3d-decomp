/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * FUN_0043cd5c (0x43CD5C) is mm's EnBigslime_SetSysMatrix. MM3D's: the matrix is a local of 3 rows, filled by column
 * (0x43CDC4 to 0x43CE00), with the position's x and z copied through core registers; the clamped height is used where
 * it is computed, without mm's yDistMinY (0x43CD80 to 0x43CDB8); a model is drawn in place of mm's display list, and
 * alpha is not read, though the callers set it (0x478FF0, 0x5010CC, 0x5013A0). */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

void FUN_0043cd5c(Vec3f* pos, PlayState* play, Model* shadowModel, f32 scaleX, f32 scaleZ, f32 scaleY, s16 rotation,
                  f32 alpha) {
    MtxF mtx;
    f32 zx = 1.0f - CLAMP(pos->y - scaleY - GBT_ROOM_5_MIN_Y, 0.0f, (GBT_ROOM_5_CENTER_Y - GBT_ROOM_5_MIN_Y) / 2) *
                        (1.0f / 1550.0f);

    mtx.mf[0][0] = zx;
    mtx.mf[1][0] = 0.0f;
    mtx.mf[2][0] = 0.0f;
    mtx.mf[0][1] = 0.0f;
    mtx.mf[1][1] = 1.0f;
    mtx.mf[2][1] = 0.0f;
    mtx.mf[0][2] = 0.0f;
    mtx.mf[1][2] = 0.0f;
    mtx.mf[2][2] = zx;
    CopyF32(&mtx.mf[0][3], &pos->x);
    mtx.mf[1][3] = GBT_ROOM_5_MIN_Y;
    CopyF32(&mtx.mf[2][3], &pos->z);

    Mtx_RotateYSInline(&mtx, rotation, MTXMODE_APPLY);
    FUN_0021d250(&mtx, MTXMODE_APPLY, scaleX, 1.0f, scaleZ);
    FUN_001fe898(shadowModel, &mtx);
    FUN_0020a898(shadowModel, 1);
}
}
