/* armcc 5.04 b82 matched TU. */
/* FUN_00220374 (0x220374): makes dust at both feet, by the floor. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00220374(PlayState* play, Player* player) {
    s32 i;
    s32 floor = player->unk_11EDC;

    if (floor == 0 || floor == 1) {
        Vec3f* pos = player->actor.shape.feetPos;

        for (i = 0; i < 2; i++, pos++) {
            func_800B1210(play, pos, &gZeroVec3f, &gZeroVec3f, 50, 30);
        }
    } else if (floor == 14) {
        Vec3f* pos = player->actor.shape.feetPos;

        for (i = 0; i < 2; i++, pos++) {
            EffectSsDust_Spawn(play, 1, pos, &gZeroVec3f, &D_007AE790, &D_0068D5FC, &D_0068D5FC, 100, 40, 17, 0);
        }
    } else {
        return false;
    }
    return true;
}
}
