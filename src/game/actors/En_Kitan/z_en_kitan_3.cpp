/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kitan/z_en_kitan.c.
 * EnKitan_WaitToAppear, with EnKitan_SpawnEffects inlined. `this` is `self`; the draw is FUN_003fdf34, and mm's
 * func_800B0F18 is FUN_004f2f14. MM3D's timer is 30, mm's 20. CopyVec3f copies the position, as the game's bytes do,
 * through core registers (CONTRIBUTING section 6).
 */
#include "game/actors/En_Kitan/z_en_kitan.h"
#include "copy_vec3f.h"

extern "C" {

static void EnKitan_SpawnEffects(EnKitan* self, PlayState* play, s32 numEffects) {
    static Color_RGBA8 sEffPrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sEffEnvColor = { 255, 255, 200, 255 };
    s32 i;
    Vec3f accel;
    Vec3f velocity;
    Vec3f pos;

    CopyVec3f(&pos, &self->actor.world.pos);

    for (i = 0; i < numEffects; i++) {
        velocity.x = Rand_CenteredFloat(10.0f);
        velocity.y = Rand_ZeroFloat(6.0f);
        velocity.z = Rand_CenteredFloat(10.0f);
        accel.x = -velocity.x * 0.05f;
        accel.y = 0.1f;
        accel.z = -velocity.x * 0.05f;
        FUN_004f2f14(play, &pos, &velocity, &accel, &sEffPrimColor, &sEffEnvColor, 400, 20, 20);
    }
}

void EnKitan_WaitToAppear(EnKitan* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        return;
    }
    EnKitan_SpawnEffects(self, play, 30);
    Actor_PlaySfx(&self->actor, NA_SE_EN_NPC_APPEAR);
    self->actor.draw = FUN_003fdf34;
    self->actionFunc = EnKitan_Appear;
    self->timer = 30;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
