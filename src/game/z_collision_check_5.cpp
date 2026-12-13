/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_collision_check.c:
 * CollisionCheck_AC_SphereVsCylinder. Its own file so the element tests stay inlined in z_collision_check_2.cpp.
 * MM3D's: the AT and AC tests are the element flag bits, the centers are Vec3f copied with Math_Vec3f_Copy, and the
 * overlap is Math3D_SphVsCylOverlapCenterDist of a Spheref and a Cylinderf.
 */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 5 off. The shared-flags test loads the AT flags into r0, and SetATvsAC computes hitPos before the AC element.
void CollisionCheck_AC_SphereVsCylinder(PlayState* play, CollisionCheckContext* colChkCtx, Collider* atCol,
                                        Collider* acCol) {
    ColliderCylinder* acCyl = (ColliderCylinder*)acCol;
    ColliderSphere* atSph = (ColliderSphere*)atCol;
    f32 overlapSize;
    f32 centerDist;

    if (!(atSph->elem.atElemFlags & ATELEM_ON) || !(acCyl->elem.acElemFlags & ACELEM_ON)) {
        return;
    }
    if (!(atSph->elem.atDmgInfo.dmgFlags & acCyl->elem.acDmgInfo.dmgFlags)) {
        return;
    }

    if (Math3D_SphVsCylOverlapCenterDist(&atSph->dim.worldSphere, &acCyl->dim, &overlapSize, &centerDist)) {
        Vec3f hitPos;
        Vec3f atPos;
        Vec3f acPos;

        Math_Vec3f_Copy(&atPos, &atSph->dim.worldSphere.center);
        Math_Vec3f_Copy(&acPos, &acCyl->dim.pos);

        if (!IS_ZERO(centerDist)) {
            f32 acToHit = acCyl->dim.radius / centerDist;

            if (acToHit <= 1.0f) {
                hitPos.x = (atPos.x - acPos.x) * acToHit + acPos.x;
                hitPos.y = (atPos.y - acPos.y) * acToHit + acPos.y;
                hitPos.z = (atPos.z - acPos.z) * acToHit + acPos.z;
            } else {
                Math_Vec3f_Copy(&hitPos, &atPos);
            }
        } else {
            Math_Vec3f_Copy(&hitPos, &atPos);
        }
        CollisionCheck_SetATvsAC(play, &atSph->base, &atSph->elem, &atPos, &acCyl->base, &acCyl->elem, &acPos, &hitPos);
    }
}
#endif
}
