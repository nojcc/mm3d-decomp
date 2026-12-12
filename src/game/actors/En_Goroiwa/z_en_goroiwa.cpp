/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Goroiwa/z_en_goroiwa.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80941FA4
 * inlines func_8093F5EC (static here) and sets unk_1CC to 75 (mm 50, 20 fps to 30 fps).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Goroiwa/z_en_goroiwa.h"

extern "C" {

#ifdef NON_MATCHING
// func_80941FA4, with func_8093F5EC inlined: 6 words off. The game pools D_80942DFC's address before 0.5f, and loads
// velocity.y for fabsf into s0 (vabs into s1) where armcc loads it into s1; otherwise the same.
static s32 func_8093F5EC(EnGoroiwa* self) {
    s32 pad;
    Vec3s* sp18 = &self->pathPoints[self->unk_1D8];

    if (self->actor.velocity.y < 0.0f) {
        self->actor.velocity.y = 0.0f;
    }

    Math_StepToF(&self->actor.velocity.y, D_80942DFC[self->unk_1E4] * 0.5f, 0.18f);
    self->actor.world.pos.x = sp18->x;
    self->actor.world.pos.z = sp18->z;

    if (Math_StepToF(&self->actor.world.pos.y, sp18->y, fabsf(self->actor.velocity.y))) {
        self->unk_1E5 |= 0x40;
        return true;
    }

    self->unk_1E5 &= ~0x40;
    return false;
}

void func_80941FA4(EnGoroiwa* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (func_8094156C(self, play) == 0) {
        if ((self->collider.base.atFlags & AT_HIT) && !(player->stateFlags3 & PLAYER_STATE3_80000)) {
            func_800B8D50(play, &self->actor, 2.0f, self->actor.yawTowardsPlayer, 0.0f, 0);
            Player_PlaySfx(player, NA_SE_PL_BODY_HIT);
            if (((self->actor.home.rot.z & 3) == 1) || ((self->actor.home.rot.z & 3) == 2)) {
                self->unk_1CC = 75;
            }
        } else if (func_8093F5EC(self)) {
            func_8093FC00(self);
            func_809419D0(self);
            self->actor.speed = 0.0f;
        }
    }
}
#endif

#ifdef NON_MATCHING
// 25 words off, same length. The three position adds are scheduled together (y and z stored with vstmia), and the
// flag or is interleaved with the word copies of the reached point. The step and the 1.0f test are mm's.
s32 func_8093F498(EnGoroiwa* self) {
    f32 magnitude;
    Vec3f point;
    Vec3s* waypoint = &self->pathPoints[self->unk_1D8];

    point.x = waypoint->x;
    point.y = waypoint->y;
    point.z = waypoint->z;

    Math_StepToF(&self->actor.speed, D_80942DFC[self->unk_1E4], 0.3f);
    Math_Vec3f_Diff(&point, &self->actor.world.pos, &self->actor.velocity);

    magnitude = Math3D_Vec3fMagnitude(&self->actor.velocity);
    if ((self->actor.speed + 1.0f) < magnitude) {
        Math_Vec3f_Scale(&self->actor.velocity, self->actor.speed / magnitude);
        self->actor.world.pos.x += self->actor.velocity.x;
        self->actor.world.pos.y += self->actor.velocity.y;
        self->actor.world.pos.z += self->actor.velocity.z;
        self->unk_1E5 &= ~0x40;
        return false;
    }

    CopyF32(&self->actor.world.pos.x, &point.x);
    CopyF32(&self->actor.world.pos.y, &point.y);
    CopyF32(&self->actor.world.pos.z, &point.z);
    self->unk_1E5 |= 0x40;
    return true;
}
#endif
}
