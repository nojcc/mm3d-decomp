/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bee/z_en_bee.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnBee_SetupFlyIdle's Animation_Change(&skelAnime, &gBeeFlyingAnim, 1.0f, 0.0f,
 *   Animation_GetLastFrame(&gBeeFlyingAnim), ANIMMODE_LOOP, -10.0f) is FUN_005a9350 with animation 0 and
 *   FUN_0060a69c's last frame of it. */
#include "game/actors/En_Bee/z_en_bee.h"

extern "C" {

void EnBee_SetupFlyIdle(EnBee* self) {
    s32 pad;
    Vec3f tempPos;
    s16 yawOffset;

    FUN_005a9350(&self->skelAnime, 0, ANIMMODE_LOOP, 0.0f, FUN_0060a69c(&self->skelAnime, 0), 0.0f, 1.0f, -10.0f);
    Math_Vec3f_Copy(&tempPos, &self->actor.home.pos);

    yawOffset = (self->instanceId * 0x700) + 0x2000;
    tempPos.x += Math_SinS(yawOffset) * 50.0f;
    tempPos.y = Rand_ZeroFloat(50.0f) + (self->actor.floorHeight + 30.0f);
    tempPos.z += Math_CosS(yawOffset) * 50.0f;

    Math_Vec3f_Copy(&self->targetPos[0], &tempPos);
    Math_Vec3f_Copy(&tempPos, &self->actor.home.pos);

    tempPos.x += Math_SinS(yawOffset - 0x4000) * 50.0f;
    tempPos.y = Rand_ZeroFloat(50.0f) + (self->actor.floorHeight + 30.0f);
    tempPos.z += Math_CosS(yawOffset - 0x4000) * 50.0f;

    Math_Vec3f_Copy(&self->targetPos[1], &tempPos);

    self->attackDelayTimer = Rand_S16Offset(20, 30);
    self->isHostile = false;
    self->actionFunc = EnBee_FlyIdle;
}
}
