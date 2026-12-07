/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_collision_check.c: AC checks MM3D compiles apart from
 * Collider_QuadSetNearestAC, which it calls rather than inlines (z_collision_check.cpp). The element tests are
 * static: MM3D inlines them. CollisionCheck_AC_QuadVsSphere keeps its two triangles on the stack where mm uses
 * file-scope ones, and copies the sphere's center, a Vec3f in MM3D. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
static s32 CollisionCheck_IsElementNotAT(ColliderElement* elem) {
    if (!(elem->atElemFlags & ATELEM_ON)) {
        return true;
    }
    return false;
}

static s32 CollisionCheck_IsElementNotAC(ColliderElement* elem) {
    if (!(elem->acElemFlags & ACELEM_ON)) {
        return true;
    }
    return false;
}

static s32 CollisionCheck_NoSharedFlags(ColliderElement* atElem, ColliderElement* acElem) {
    if (!(atElem->atDmgInfo.dmgFlags & acElem->acDmgInfo.dmgFlags)) {
        return true;
    }
    return false;
}

// 5 words off: the shared-flags test and the last call's arguments take their registers in another order.
void CollisionCheck_AC_QuadVsSphere(PlayState* play, CollisionCheckContext* colChkCtx, Collider* atCol,
                                    Collider* acCol) {
    ColliderQuad* atQuad = (ColliderQuad*)atCol;
    TriNorm tri1;
    TriNorm tri2;
    Vec3f hitPos;
    ColliderSphere* acSph = (ColliderSphere*)acCol;

    if (CollisionCheck_IsElementNotAT(&atQuad->elem)) {
        return;
    }
    if (CollisionCheck_IsElementNotAC(&acSph->elem) || CollisionCheck_NoSharedFlags(&atQuad->elem, &acSph->elem)) {
        return;
    }

    FUN_003dae00(&tri1, &atQuad->dim.quad[2], &atQuad->dim.quad[3], &atQuad->dim.quad[1]);
    FUN_003dae00(&tri2, &atQuad->dim.quad[2], &atQuad->dim.quad[1], &atQuad->dim.quad[0]);

    if ((FUN_0023c818(&acSph->dim.worldSphere, &tri1, &hitPos)) ||
        (FUN_0023c818(&acSph->dim.worldSphere, &tri2, &hitPos))) {
        if (Collider_QuadSetNearestAC(play, atQuad, &hitPos)) {
            Vec3f atPos;
            Vec3f acPos;

            Math_Vec3f_Copy(&acPos, &acSph->dim.worldSphere.center);
            FUN_004f040c(atQuad, &atPos);
            FUN_004f8bd8(play, &atQuad->base, &atQuad->elem, &atPos, &acSph->base, &acSph->elem, &acPos, &hitPos);
        }
    }
}
#endif
}
