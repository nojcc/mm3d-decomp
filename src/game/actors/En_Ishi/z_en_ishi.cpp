/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ishi/z_en_ishi.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * - EnIshi_SpawnDebrisSmallRock passes EffectSsKakera_Spawn a model index (8, gameplay_field_keep's, or 0,
 *   object_ishi's) where mm passes a display list, and reads ENISHI_GET_USE_OBJECT once (useObject) for both the
 *   model and the object id. sObjectIds and sIshiSmallRockDebrisScales are file statics in mm (and in En_Ishi's .data
 *   block of the game); they are declared extern at their addresses until the file's .data block can be defined. */
#include "game/actors/En_Ishi/z_en_ishi.h"

extern "C" {

void EnIshi_SpawnDebrisSmallRock(Actor* thisx, PlayState* play) {
    EnIshi* self = (EnIshi*)thisx;
    s32 i;
    s16 objectId;
    s32 debrisModel;
    Vec3f velocity;
    Vec3f pos;
    s32 useObject = ENISHI_GET_USE_OBJECT(&self->actor);

    if (!useObject) {
        debrisModel = 8; // gameplay_field_keep's small rock
    } else {
        debrisModel = 0; // object_ishi's small rock
    }

    objectId = sEnIshiObjectIds[useObject];

    for (i = 0; i < ARRAY_COUNT(sIshiSmallRockDebrisScales); i++) {
        pos.x = ((Rand_ZeroOne() - 0.5f) * 8.0f) + self->actor.world.pos.x;
        pos.y = (Rand_ZeroOne() * 5.0f) + self->actor.world.pos.y + 5.0f;
        pos.z = ((Rand_ZeroOne() - 0.5f) * 8.0f) + self->actor.world.pos.z;
        Math_Vec3f_Copy(&velocity, &self->actor.velocity);

        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            velocity.x *= 0.6f;
            velocity.y *= -0.3f;
            velocity.z *= 0.6f;
        } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            velocity.x *= -0.5f;
            velocity.y *= 0.5f;
            velocity.z *= -0.5f;
        }

        velocity.x += (Rand_ZeroOne() - 0.5f) * 11.0f;
        velocity.y += (Rand_ZeroOne() * 7.0f) + 6.0f;
        velocity.z += (Rand_ZeroOne() - 0.5f) * 11.0f;

        // -420: gravity
        // 40:life
        EffectSsKakera_Spawn(play, &pos, &velocity, &pos, -420, ((s32)Rand_Next() > 0) ? 65 : 33, 30, 5, 0,
                             sIshiSmallRockDebrisScales[i], 3, 10, 40, -1, objectId, debrisModel);
    }
}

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
