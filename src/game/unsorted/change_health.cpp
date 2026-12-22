/* armcc 5.04 b82 matched TU. */
/* FUN_0021e314 (0x21E314): mm's Health_ChangeBy: changes the player's health, halving damage with double defense;
 * returns whether any is left. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_0021e314(PlayState* play, s32 healthChange) {
    if (healthChange > 0) {
        Audio_PlaySfx(0x1000777);
    } else if (gCommonData.save.doubleDefense != 0 && healthChange < 0) {
        healthChange >>= 1;
    }
    gCommonData.save.health += healthChange;
    if (((void)0, gCommonData.save.health) > ((void)0, gCommonData.save.healthCapacity)) {
        gCommonData.save.health = gCommonData.save.healthCapacity;
    }
    if (((void)0, gCommonData.save.health) <= 0) {
        gCommonData.save.health = 0;
        return false;
    }
    return true;
}
}
