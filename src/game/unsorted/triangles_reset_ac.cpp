/* armcc 5.04 b82 matched TU. */
/* FUN_0038c298 (0x38C298): clears the AC hits of its triangles. Written from the game's code. */
#include "global.h"

extern "C" {

static void Collider_ResetACBase(PlayState* play, Collider* col) {
    col->acFlags &= ~2;
    col->acFlags &= ~0x80;
    col->ac = NULL;
}
static void Collider_ResetACElement(PlayState* play, ColliderElement* elem) {
    elem->acElemFlags &= ~2;
    elem->acElemFlags &= ~0x80;
    elem->acHit = NULL;
    elem->acHitElem = NULL;
    elem->acDmgInfo.hitPos.x = elem->acDmgInfo.hitPos.y = elem->acDmgInfo.hitPos.z = 0;
}
static s32 Collider_ResetTrisElementAC(PlayState* play, ColliderTrisElement* trisElem) {
    Collider_ResetACElement(play, &trisElem->base);
    return 1;
}
s32 FUN_0038c298(PlayState* play, Collider* col) {
    ColliderTrisElement* trisElem;
    ColliderTris* tris = (ColliderTris*)col;

    Collider_ResetACBase(play, &tris->base);
    for (trisElem = tris->elements; trisElem < &tris->elements[tris->count]; trisElem++) {
        Collider_ResetTrisElementAC(play, trisElem);
    }
    return 1;
}
}
