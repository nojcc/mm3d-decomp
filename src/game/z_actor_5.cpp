/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * func_800BE184, in its own unit so the one-caller statics in z_actor.cpp stay inlined.
 * PLAYER_MELEE_WEAPON_STATE_0 is 0. */
#include "global.h"

#define PLAYER_MELEE_WEAPON_STATE_0 0

extern "C" {

#ifdef NON_MATCHING
// 23 off, same length. The player, the yaw, and the two angle differences are in different registers
// from the game.
s32 func_800BE184(PlayState* play, Actor* actor, f32 xzDist, s16 arg3, s16 arg4, s16 arg5) {
    Player* player = GET_PLAYER(play);
    s16 phi = BINANG_SUB(BINANG_ROT180(actor->yawTowardsPlayer), player->actor.shape.rot.y);
    s16 yawDiff = actor->yawTowardsPlayer - arg5;

    if ((actor->xzDistToPlayer <= xzDist) && (player->meleeWeaponState != PLAYER_MELEE_WEAPON_STATE_0)) {
        if ((arg4 >= ABS_ALT(phi)) && (arg3 >= ABS_ALT(yawDiff))) {
            return true;
        }
    }

    return false;
}
#endif
}
