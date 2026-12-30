/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_player_lib.c.
 * FUN_002222c4 (0x2222C4) is func_80126440, as MM3D has it at 0x216328 (src/game/z_player_lib_3.cpp), with a second
 * quad; 0x2148BC calls it with the player's weapon quads. The second quad is reset with the first, and set from the
 * base and the tip of now to those of the time before while AREG(14) is over -2 and the two differ (0x22241C to
 * 0x2224A8). The vectors are assigned where 0x216328 calls Math_Vec3f_Copy (0x2223A8, 0x2224D8), and while weaponInfo
 * is not active the tip and the base are set before those of the time before (0x2223A8 to 0x2223D4). */
#include "global.h"
#include "z3Dregs.h"

extern "C" {

s32 FUN_002222c4(PlayState* play, ColliderQuad* collider, ColliderQuad* collider2, WeaponInfo* weaponInfo,
                 Vec3f* newTip, Vec3f* newBase) {
    if (!weaponInfo->active) {
        if (collider != NULL) {
            Collider_ResetQuadAT(play, &collider->base);
            Collider_ResetQuadAT(play, &collider2->base);
        }
        weaponInfo->tip = *newTip;
        weaponInfo->base = *newBase;
        weaponInfo->prevTip = *newTip;
        weaponInfo->prevBase = *newBase;
        weaponInfo->active = true;

        return true;
    }

    if ((weaponInfo->tip.x == newTip->x) && (weaponInfo->tip.y == newTip->y) && (weaponInfo->tip.z == newTip->z) &&
        (weaponInfo->base.x == newBase->x) && (weaponInfo->base.y == newBase->y) &&
        (weaponInfo->base.z == newBase->z)) {
        if (collider != NULL) {
            Collider_ResetQuadAT(play, &collider->base);
            Collider_ResetQuadAT(play, &collider2->base);
        }

        return false;
    }

    if (collider != NULL) {
        Collider_SetQuadVertices(collider, newBase, newTip, &weaponInfo->base, &weaponInfo->tip);
        CollisionCheck_SetAT(play, &play->colChkCtx, &collider->base);

        if (AREG(14) > -2) {
            if ((weaponInfo->base.x != weaponInfo->prevBase.x) || (weaponInfo->base.y != weaponInfo->prevBase.y) ||
                (weaponInfo->base.z != weaponInfo->prevBase.z) || (weaponInfo->tip.x != weaponInfo->prevTip.x) ||
                (weaponInfo->tip.y != weaponInfo->prevTip.y) || (weaponInfo->tip.z != weaponInfo->prevTip.z)) {
                Collider_SetQuadVertices(collider2, &weaponInfo->base, &weaponInfo->tip, &weaponInfo->prevBase,
                                         &weaponInfo->prevTip);
                CollisionCheck_SetAT(play, &play->colChkCtx, &collider2->base);
            }
        }
    }

    weaponInfo->prevTip = weaponInfo->tip;
    weaponInfo->prevBase = weaponInfo->base;
    weaponInfo->base = *newBase;
    weaponInfo->tip = *newTip;
    weaponInfo->active = true;

    return true;
}
}
