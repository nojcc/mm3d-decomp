/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_collision_check.c.
 * FUN_0020f690, mm's Collider_ResetCylinderAC, and FUN_0020f704, its Collider_ResetQuadAC by its slot in the AC reset
 * table (0x668704): these and a sphere's AC reset compile to the same code. The helpers clear the flags before the
 * pointers (0x20F69C, 0x20F6A4; 0x20F6B0, 0x20F6B4) and hitPos last (0x20F6BC), as in z_collision_check.cpp.
 * FUN_0034ee7c is its Collider_ResetSphereAC by its slot in the same table (0x668708). */
#include "global.h"

extern "C" {

static void Collider_ResetACBase(PlayState* play, Collider* col) {
    col->acFlags &= ~(AC_HIT | AC_BOUNCED);
    col->ac = NULL;
}

static void Collider_ResetACElement(PlayState* play, ColliderElement* elem) {
    elem->acElemFlags &= ~ACELEM_HIT;
    elem->acElemFlags &= ~ACELEM_DRAW_HITMARK;
    elem->acHit = NULL;
    elem->acHitElem = NULL;
    elem->acDmgInfo.hitPos.x = elem->acDmgInfo.hitPos.y = elem->acDmgInfo.hitPos.z = 0;
}

s32 FUN_0020f690(PlayState* play, Collider* col) {
    ColliderCylinder* cyl = (ColliderCylinder*)col;

    Collider_ResetACBase(play, &cyl->base);
    Collider_ResetACElement(play, &cyl->elem);
    return 1;
}

s32 FUN_0020f704(PlayState* play, Collider* col) {
    ColliderQuad* quad = (ColliderQuad*)col;

    Collider_ResetACBase(play, &quad->base);
    Collider_ResetACElement(play, &quad->elem);
    return 1;
}

s32 FUN_0034ee7c(PlayState* play, Collider* col) {
    ColliderSphere* sph = (ColliderSphere*)col;

    Collider_ResetACBase(play, &sph->base);
    Collider_ResetACElement(play, &sph->elem);
    return 1;
}
}
