/* armcc 5.04 b82 matched TU. */
/* FUN_0038c298 (0x38C298): clears the AC hits of its triangles. Written from the game's code. */
#include "global.h"

extern "C" {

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
