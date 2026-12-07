/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ishi/z_en_ishi.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Ishi/z_en_ishi.h"

extern "C" {

void EnIshi_SpawnDustSmallRock(Actor* thisx, PlayState* play) {
    Vec3f pos;

    Math_Vec3f_Copy(&pos, &thisx->world.pos);
    if (thisx->bgCheckFlags & BGCHECKFLAG_GROUND) {
        pos.x += 2.0f * thisx->velocity.x;
        pos.y -= 2.0f * thisx->velocity.y;
        pos.z += 2.0f * thisx->velocity.z;
    } else if (thisx->bgCheckFlags & BGCHECKFLAG_WALL) {
        pos.x -= 2.0f * thisx->velocity.x;
        pos.y += 2.0f * thisx->velocity.y;
        pos.z -= 2.0f * thisx->velocity.z;
    }

    // 60: distance from center
    // 3: count of particle
    // 80: scale multiplier
    // 60: scale scale step,
    func_800BBFB0(play, &pos, 60.0f, 3, 80, 60, true);
}

void EnIshi_SpawnDustBoulder(Actor* thisx, PlayState* play) {
    Vec3f pos;

    Math_Vec3f_Copy(&pos, &thisx->world.pos);
    if (thisx->bgCheckFlags & BGCHECKFLAG_GROUND) {
        pos.x += 2.0f * thisx->velocity.x;
        pos.y -= 2.0f * thisx->velocity.y;
        pos.z += 2.0f * thisx->velocity.z;
    } else if (thisx->bgCheckFlags & BGCHECKFLAG_WALL) {
        pos.x -= 2.0f * thisx->velocity.x;
        pos.y += 2.0f * thisx->velocity.y;
        pos.z -= 2.0f * thisx->velocity.z;
    }

    // 140: distance from center
    // 10: count of particle
    // 180: scale multiplier
    // 90: scale scale step,
    func_800BBFB0(play, &pos, 140.0f, 10, 180, 90, true);
}
}
