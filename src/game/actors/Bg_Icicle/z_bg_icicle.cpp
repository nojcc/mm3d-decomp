/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. BgIcicle_UpdateAttacked is
 * static and inlined into BgIcicle_Update; BgIcicle_Break stays out of line. MM3D's BgIcicle_Break builds sAccel with a
 * constructor (a guarded function-local static) and spawns 5 pieces per row (mm 10).
 * BgIcicle_Shiver plays the swing every 6 frames (mm's 4, for 30 fps) and the sound is 0x100032A.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_003c3fac (mm's BgIcicle_Destroy) also frees MM3D's model (0x3C3FD4). */
#include "game/actors/Bg_Icicle/z_bg_icicle.h"

extern "C" {

#ifdef NON_MATCHING
// 38 words off: the game keeps 8.0f in s22 and copies it into s16 each pass, using s16 both for Rand_CenteredFloat's
// argument and to accumulate velocity.y (armcc: one register for 8.0f, velocity.y built in s0), so one more VFP
// register is saved and the constants load into other registers; the guard's release NOP counts until linked.
void BgIcicle_Break(BgIcicle* self, PlayState* play, f32 arg2) {
    static Vec3fCtor sAccel(0.0f, -1.0f, 0.0f);
    static Color_RGBA8 sPrimColor = { 170, 255, 255, 255 };
    static Color_RGBA8 sEnvColor = { 0, 50, 100, 255 };
    Vec3f velocity;
    Vec3f pos;
    s32 j;
    s32 i;

    SoundSource_PlaySfxAtFixedWorldPos(play, &self->dyna.actor.world.pos, 30, NA_SE_EV_ICE_BROKEN);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            pos.x = self->dyna.actor.world.pos.x + Rand_CenteredFloat(8.0f);
            pos.y = self->dyna.actor.world.pos.y + (Rand_ZeroOne() * arg2) + (i * arg2);
            pos.z = self->dyna.actor.world.pos.z + Rand_CenteredFloat(8.0f);

            velocity.x = Rand_CenteredFloat(7.0f);
            velocity.z = Rand_CenteredFloat(7.0f);
            velocity.y = (Rand_ZeroOne() * 4.0f) + 8.0f;

            EffectSsEnIce_Spawn(play, &pos, (Rand_ZeroOne() * 0.2f) + 0.1f, &velocity, &sAccel, &sPrimColor, &sEnvColor,
                                30);
        }
    }
}
#endif

#ifdef NON_MATCHING
static void BgIcicle_UpdateAttacked(BgIcicle* self, PlayState* play) {
    s32 dropItem00Id;

    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;

        if (self->dyna.actor.params == ICICLE_STALAGMITE_RANDOM_DROP) {
            BgIcicle_Break(self, play, 50.0f);

            if (self->unk_160 != 0xFF) {
                Item_DropCollectibleRandom(play, NULL, &self->dyna.actor.world.pos, self->unk_160 << 4);
            }
        } else if (self->dyna.actor.params == ICICLE_STALAGMITE_FIXED_DROP) {
            dropItem00Id = func_800A8150(self->unk_160);
            BgIcicle_Break(self, play, 50.0f);
            Item_DropCollectible(play, &self->dyna.actor.world.pos, (self->unk_161 << 8) | dropItem00Id);
        } else {
            if (self->dyna.actor.params == ICICLE_STALACTITE_REGROW) {
                BgIcicle_Break(self, play, 40.0f);
                self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 120.0f;
                FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
                self->actionFunc = BgIcicle_Regrow;
                return;
            }

            BgIcicle_Break(self, play, 40.0f);
        }

        Actor_Kill(&self->dyna.actor);
    }
}

// 2 words off: before the tail call to CollisionCheck_SetAC the game pops d8 and then sets r0 to play; armcc sets
// r0 first. Dropping the pad and passing thisx to Collider_UpdateCylinder tried.
void BgIcicle_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIcicle* self = (BgIcicle*)thisx;

    BgIcicle_UpdateAttacked(self, play);
    self->actionFunc(self, play);

    if (self->actionFunc != BgIcicle_Regrow) {
        Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

#ifdef NON_MATCHING
// 22 words off, four long. 0.5 is reloaded after the second Rand_ZeroOne and the (0.5 * rand + 0.5) is a second
// vmla; the game keeps 0.5 in s16 across that call and builds the offset in s17 before it. The swing is every 6
// frames, mm's 4.
void BgIcicle_Shiver(BgIcicle* self, PlayState* play) {
    s32 randSign;
    f32 rand;

    if (self->shiverTimer != 0) {
        self->shiverTimer--;
    }

    if (!(self->shiverTimer % 6)) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_ICE_SWING);
    }

    if (self->shiverTimer == 0) {
        CopyF32(&self->dyna.actor.world.pos.x, &self->dyna.actor.home.pos.x);
        CopyF32(&self->dyna.actor.world.pos.z, &self->dyna.actor.home.pos.z);

        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
        self->actionFunc = BgIcicle_Fall;
    } else {
        rand = Rand_ZeroOne();
        randSign = (Rand_ZeroOne() < 0.5f) ? -1 : 1;
        self->dyna.actor.world.pos.x = (randSign * ((0.5f * rand) + 0.5f)) + self->dyna.actor.home.pos.x;
        rand = Rand_ZeroOne();
        randSign = (Rand_ZeroOne() < 0.5f) ? -1 : 1;
        self->dyna.actor.world.pos.z = (randSign * ((0.5f * rand) + 0.5f)) + self->dyna.actor.home.pos.z;
    }
}
#endif

void FUN_003c3fac(Actor* thisx, PlayState* play) {
    BgIcicle* self = (BgIcicle*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
} // extern "C"
