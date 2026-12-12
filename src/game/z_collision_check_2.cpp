/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_collision_check.c: the checks MM3D compiles in a
 * second unit, near 0x500000, apart from Collider_QuadSetNearestAC, which it calls rather than inlines
 * (z_collision_check.cpp). The element tests are static: MM3D inlines them. CollisionCheck_AC_QuadVsSphere keeps
 * its two triangles on the stack where mm uses file-scope ones. MM3D's sphere centers are Vec3f, so they are copied
 * where mm converts a Vec3s. CollisionCheck_OC_JntSphVsJntSph copies both element centers the same way. */
#include "global.h"

extern "C" {

// mm's CollisionCheck_OC_JntSphVsSphere; the game has two copies of its code.
void FUN_00500ad4(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol, Collider* rightCol) {
    ColliderJntSph* leftJntSph = (ColliderJntSph*)leftCol;
    ColliderSphere* rightSph = (ColliderSphere*)rightCol;
    ColliderJntSphElement* leftJntSphElem;
    f32 overlapSize;

    if ((leftJntSph->count > 0) && (leftJntSph->elements != NULL) && (leftJntSph->base.ocFlags1 & OCELEM_ON) &&
        (rightSph->base.ocFlags1 & OCELEM_ON) && (rightSph->elem.ocElemFlags & OCELEM_ON)) {
        for (leftJntSphElem = leftJntSph->elements; leftJntSphElem < &leftJntSph->elements[leftJntSph->count];
             leftJntSphElem++) {
            if (!(leftJntSphElem->base.ocElemFlags & OCELEM_ON)) {
                continue;
            }
            if (Math3D_SphVsSphOverlap(&leftJntSphElem->dim.worldSphere, &rightSph->dim.worldSphere, &overlapSize)) {
                Vec3f leftPos;
                Vec3f rightPos;

                Math_Vec3f_Copy(&leftPos, &leftJntSphElem->dim.worldSphere.center);
                Math_Vec3f_Copy(&rightPos, &rightSph->dim.worldSphere.center);
                CollisionCheck_SetOCvsOC(play, &leftJntSph->base, &leftJntSphElem->base, &leftPos, &rightSph->base,
                                         &rightSph->elem, &rightPos, overlapSize);
            }
        }
    }
}

void CollisionCheck_OC_JntSphVsJntSph(PlayState* play, CollisionCheckContext* colChkCtx, Collider* leftCol,
                                      Collider* rightCol) {
    ColliderJntSph* leftJntSph = (ColliderJntSph*)leftCol;
    ColliderJntSph* rightJntSph = (ColliderJntSph*)rightCol;
    ColliderJntSphElement* leftJntSphElem;
    ColliderJntSphElement* rightJntSphElem;
    f32 overlapSize;

    if ((leftJntSph->count > 0) && (leftJntSph->elements != NULL) && (rightJntSph->count > 0) &&
        (rightJntSph->elements != NULL) && (leftJntSph->base.ocFlags1 & OCELEM_ON) &&
        (rightJntSph->base.ocFlags1 & OCELEM_ON)) {
        for (leftJntSphElem = leftJntSph->elements; leftJntSphElem < &leftJntSph->elements[leftJntSph->count];
             leftJntSphElem++) {
            if (!(leftJntSphElem->base.ocElemFlags & OCELEM_ON)) {
                continue;
            }
            for (rightJntSphElem = rightJntSph->elements; rightJntSphElem < &rightJntSph->elements[rightJntSph->count];
                 rightJntSphElem++) {
                if (!(rightJntSphElem->base.ocElemFlags & OCELEM_ON)) {
                    continue;
                }
                if (Math3D_SphVsSphOverlap(&leftJntSphElem->dim.worldSphere, &rightJntSphElem->dim.worldSphere,
                                           &overlapSize)) {
                    Vec3f leftPos;
                    Vec3f rightPos;

                    Math_Vec3f_Copy(&leftPos, &leftJntSphElem->dim.worldSphere.center);
                    Math_Vec3f_Copy(&rightPos, &rightJntSphElem->dim.worldSphere.center);
                    CollisionCheck_SetOCvsOC(play, &leftJntSph->base, &leftJntSphElem->base, &leftPos,
                                             &rightJntSph->base, &rightJntSphElem->base, &rightPos, overlapSize);
                }
            }
        }
    }
}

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

// 5 words off, as CollisionCheck_AC_QuadVsSphere.
void CollisionCheck_AC_SphereVsQuad(PlayState* play, CollisionCheckContext* colChkCtx, Collider* atCol,
                                    Collider* acCol) {
    ColliderSphere* atSph = (ColliderSphere*)atCol;
    TriNorm tri1;
    TriNorm tri2;
    Vec3f hitPos;
    ColliderQuad* acQuad = (ColliderQuad*)acCol;

    if (CollisionCheck_IsElementNotAT(&atSph->elem)) {
        return;
    }
    if (CollisionCheck_IsElementNotAC(&acQuad->elem) || CollisionCheck_NoSharedFlags(&atSph->elem, &acQuad->elem)) {
        return;
    }

    FUN_003dae00(&tri1, &acQuad->dim.quad[2], &acQuad->dim.quad[3], &acQuad->dim.quad[1]);
    FUN_003dae00(&tri2, &acQuad->dim.quad[1], &acQuad->dim.quad[0], &acQuad->dim.quad[2]);

    if (FUN_0023c818(&atSph->dim.worldSphere, &tri1, &hitPos) ||
        FUN_0023c818(&atSph->dim.worldSphere, &tri2, &hitPos)) {
        Vec3f atPos;
        Vec3f acPos;

        Math_Vec3f_Copy(&atPos, &atSph->dim.worldSphere.center);
        FUN_004f040c(acQuad, &acPos);
        CollisionCheck_SetATvsAC(play, &atSph->base, &atSph->elem, &atPos, &acQuad->base, &acQuad->elem, &acPos,
                                 &hitPos);
    }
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
            CollisionCheck_SetATvsAC(play, &atQuad->base, &atQuad->elem, &atPos, &acSph->base, &acSph->elem, &acPos,
                                     &hitPos);
        }
    }
}
#endif
}
