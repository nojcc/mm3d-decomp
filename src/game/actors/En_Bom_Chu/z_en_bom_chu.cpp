/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Chu/z_en_bom_chu.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnBomChu_UpdateFloorPoly sets unk_2A4 when the floor's normal points down (y < 0) before the cross product, and
 *   builds the rotation in a matrix of its own: FUN_0022d578 for Matrix_RotateAxisF (no mode) and FUN_00224540 for
 *   Matrix_MultVec3f; FUN_0022de58 is mm's Math_FAcosF.
 * FUN_002a57ac is mm's EnBomChu_WaitForDeath: EnBomChu_Explode stores it as actionFunc (0x3BC0B8) with timer 1.
 */
#include "game/actors/En_Bom_Chu/z_en_bom_chu.h"

extern "C" {

void FUN_002a57ac(EnBomChu* self, PlayState* play) {
    if (self->timer == 0) {
        Actor_Kill(&self->actor);
    }
}

#ifdef NON_MATCHING
// 4 words off: the game sets up &mtx after &vec for FUN_0022d578, and &mtx then &vec then &axisLeft for FUN_00224540,
// as in EnFu's limb draw; armcc sets them up last to first.
s32 EnBomChu_UpdateFloorPoly(EnBomChu* self, CollisionPoly* floorPoly, PlayState* play) {
    Vec3f normal;
    MtxF mtx;
    Vec3f vec;
    f32 angle;
    f32 magnitude;
    f32 normDotUp;

    self->actor.floorPoly = floorPoly;

    if (floorPoly != NULL) {
        normal.x = COLPOLY_GET_NORMAL(floorPoly->normal.x);
        normal.y = COLPOLY_GET_NORMAL(floorPoly->normal.y);
        normal.z = COLPOLY_GET_NORMAL(floorPoly->normal.z);
    } else {
        EnBomChu_Explode(self, play);
        return false;
    }

    normDotUp = DOTXYZ(normal, self->axisUp);
    if (fabsf(normDotUp) >= 0.999f) {
        return false;
    }

    angle = FUN_0022de58(normDotUp);
    if (angle < 0.001f) {
        return false;
    }

    if (normal.y >= 0.0f) {
        self->unk_2A4 = false;
    } else {
        self->unk_2A4 = true;
    }
    Math3D_Vec3f_Cross(&self->axisUp, &normal, &vec);

    magnitude = Math3D_Vec3fMagnitude(&vec);
    if (magnitude < 0.001f) {
        EnBomChu_Explode(self, play);
        return false;
    }

    Math_Vec3f_Scale(&vec, 1.0f / magnitude);
    FUN_0022d578(&mtx, &vec, angle);
    FUN_00224540(&vec, &mtx, &self->axisLeft);
    Math_Vec3f_Copy(&self->axisLeft, &vec);
    Math3D_Vec3f_Cross(&self->axisLeft, &normal, &self->axisForwards);

    magnitude = Math3D_Vec3fMagnitude(&self->axisForwards);
    if (magnitude < 0.001f) {
        EnBomChu_Explode(self, play);
        return false;
    }

    Math_Vec3f_Scale(&self->axisForwards, 1.0f / magnitude);
    Math_Vec3f_Copy(&self->axisUp, &normal);
    return true;
}
#endif
}
