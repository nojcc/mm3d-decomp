/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Sibuki/z_eff_ss_sibuki.c.
 * Function body changed in three places: `this` is `self` in C++ as in zeldaret/oot3d; the player
 * is the head of the player category's list (GET_PLAYER casts it to Player*); and the scale steps
 * down by 2 a frame where the N64 game's steps by 3, as MM3D's bytes do. Its unused `pad` is gone. */
#include "global.h"

#define rMoveDelay regs[8]
#define rDirection regs[9]
#define rScale regs[10]

extern "C" {

void EffectSsSibuki_Update(PlayState* play, u32 index, EffectSs* self) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;
    f32 xzVelScale;

    if (self->pos.y <= player->floorHeight) {
        self->life = 0;
    }

    if (self->rMoveDelay != 0) {
        self->rMoveDelay--;

        if (self->rMoveDelay == 0) {
            s16 yaw = Camera_GetInputDirYaw(Play_GetCamera(play, CAM_ID_MAIN));

            xzVelScale = ((200.0f + KREG(20)) * 0.01f) + ((0.1f * Rand_ZeroOne()) * (KREG(23) + 20.0f));

            if (self->rDirection != 0) {
                xzVelScale *= -1.0f;
            }

            self->velocity.x = Math_CosS(yaw) * xzVelScale;
            self->velocity.z = -Math_SinS(yaw) * xzVelScale;

            self->velocity.y = ((700.0f + KREG(21)) * 0.01f) + ((0.1f * Rand_ZeroOne()) * (KREG(24) + 20.0f));
            self->accel.y = ((-100.0f + KREG(22)) * 0.01f) + ((0.1f * Rand_ZeroOne()) * KREG(25));

            if (KREG(3) != 0) {
                self->velocity.x *= (KREG(3) * 0.01f);
                self->velocity.y *= (KREG(3) * 0.01f);
                self->velocity.z *= (KREG(3) * 0.01f);
                self->accel.y *= (KREG(4) * 0.01f);
            }
        }
    } else {
        if (self->rScale != 0) {
            self->rScale = (self->rScale - KREG(26)) - 2;
        }
    }
}
}
