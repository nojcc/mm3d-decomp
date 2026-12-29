/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_collision_check.c.
 * CollisionCheck_AC_CylVsCyl is NON_MATCHING: see the comment on it. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// As mm's, but for FUN_004a7efc, where mm calls Math3D_CylVsCylOverlapCenterDist. 47 words off: the game tests the
// sizes before it saves registers (0x503CE0).
s32 FUN_004a7efc(Cylinderf* ca, Cylinderf* cb, f32* overlapSize, f32* centerDist); // 0x4A7EFC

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

void CollisionCheck_AC_CylVsCyl(PlayState* play, CollisionCheckContext* colChkCtx, Collider* atCol, Collider* acCol) {
    ColliderCylinder* atCyl = (ColliderCylinder*)atCol;
    ColliderCylinder* acCyl = (ColliderCylinder*)acCol;
    f32 overlapSize;
    f32 centerDist;

    if ((atCyl->dim.radius > 0) && (atCyl->dim.height > 0) && (acCyl->dim.radius > 0) && (acCyl->dim.height > 0)) {
        if (CollisionCheck_IsElementNotAC(&acCyl->elem)) {
            return;
        }
        if (CollisionCheck_IsElementNotAT(&atCyl->elem)) {
            return;
        }
        if (CollisionCheck_NoSharedFlags(&atCyl->elem, &acCyl->elem)) {
            return;
        }

        if (FUN_004a7efc(&atCyl->dim, &acCyl->dim, &overlapSize, &centerDist)) {
            Vec3f hitPos;
            Vec3f atPos;
            Vec3f acPos;

            Math_Vec3f_Copy(&atPos, &atCyl->dim.pos);
            Math_Vec3f_Copy(&acPos, &acCyl->dim.pos);
            if (!IS_ZERO(centerDist)) {
                f32 acToHit = acCyl->dim.radius / centerDist;
                f32 height;

                hitPos.y = atCyl->dim.pos.y + atCyl->dim.yShift + atCyl->dim.height * 0.5f;
                height = acCyl->dim.pos.y + acCyl->dim.yShift;

                if (hitPos.y < height) {
                    hitPos.y = height;
                } else {
                    height += acCyl->dim.height;
                    if (hitPos.y > height) {
                        hitPos.y = height;
                    }
                }
                hitPos.x = (atCyl->dim.pos.x - acCyl->dim.pos.x) * acToHit + acCyl->dim.pos.x;
                hitPos.z = (atCyl->dim.pos.z - acCyl->dim.pos.z) * acToHit + acCyl->dim.pos.z;
            } else {
                Math_Vec3f_Copy(&hitPos, &acCyl->dim.pos);
            }
            CollisionCheck_SetATvsAC(play, &atCyl->base, &atCyl->elem, &atPos, &acCyl->base, &acCyl->elem, &acPos,
                                     &hitPos);
        }
    }
}
#endif
}
