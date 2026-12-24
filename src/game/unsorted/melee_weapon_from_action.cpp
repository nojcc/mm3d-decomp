/* armcc 5.04 b82 matched TU. */
/* FUN_001d8a10 (0x1D8A10): as mm's Player_MeleeWeaponFromIA: the melee weapon (1 to 6) of an item action, 0 for
 * none. FUN_0021b9e8 (0x21B9E8): as mm's Player_GetMeleeWeaponHeld: the same for the action the player holds.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001d8a10(s32 itemAction) {
    s32 weapon = itemAction - 2;

    if (weapon < 1) {
        return 0;
    }
    if (weapon > 6) {
        return 0;
    }
    return weapon;
}

s32 FUN_0021b9e8(Player* player) {
    s32 weapon = player->heldItemAction - 2;

    if (weapon < 1) {
        return 0;
    }
    if (weapon > 6) {
        return 0;
    }
    return weapon;
}
}
