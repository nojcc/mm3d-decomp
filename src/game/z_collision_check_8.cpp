/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_collision_check.c.
 * FUN_0020f690, mm's Collider_ResetCylinderAC. Its own unit: a cylinder's and a sphere's AC resets compile to the
 * same code. The helpers clear the flags before the pointers, which is this function's store order. */
#include "global.h"

extern "C" {

static void Collider_ResetACBase(PlayState* play, Collider* col) {
    col->acFlags &= ~(AC_HIT | AC_BOUNCED);
    col->ac = NULL;
}

static void Collider_ResetACElement(PlayState* play, ColliderElement* elem) {
    elem->acElemFlags &= ~(ACELEM_HIT | ACELEM_DRAW_HITMARK);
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
}
