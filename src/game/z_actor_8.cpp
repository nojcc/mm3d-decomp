/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_GetScreenPos, in its own unit so the matched functions in z_actor.cpp are left alone.
 * The screen is 400 by 240, so the half width is 200 and the half height is 120. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 2 off, same length. The stack frame is 20 bytes, where the game's is 16.
void Actor_GetScreenPos(PlayState* play, Actor* actor, s16* posX, s16* posY) {
    Vec3f projectedPos;
    f32 invW;

    Actor_GetProjectedPos(play, &actor->focus.pos, &projectedPos, &invW);
    *posX = projectedPos.x * invW * (SCREEN_WIDTH / 2) + (SCREEN_WIDTH / 2);
    *posY = projectedPos.y * invW * (-SCREEN_HEIGHT / 2) + (SCREEN_HEIGHT / 2);
}
#endif
}
