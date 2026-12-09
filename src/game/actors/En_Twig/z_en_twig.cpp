/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Twig/z_en_twig.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: sCurrentRing,
 * sRingCount and sRingNotCollected are PlayState's; the function-local Vec3f statics (D_80AC10D0, sKiraVel and
 * sKiraAccel) are built at run time on first use (Vec3fCtor; mm's are constant data). func_80AC0AC8 turns the ring
 * every 6 frames (unk_17A counts to 5, mm's 3), adding 0x2000 before it clears the counter, and reads the player's
 * waist through FUN_0022323c; FUN_0024a378 is mm's SubS_ConstructPlane, FUN_001d8ce4 its Math3D_LineSegVsPlane,
 * FUN_004e9810 and FUN_004d66a0 its DynaPoly_EnableCollision and DynaPoly_DisableCollision. func_80AC0CC4 is
 * static (MM3D inlines it). func_80AC0D2C turns and shrinks by 2 / 3 of mm's steps (30 frames a second) and calls
 * FUN_001e8770, a copy of Rand_Centered. */
#include "game/actors/En_Twig/z_en_twig.h"

extern "C" {

static void func_80AC0CC4(EnTwig* self, PlayState* play) {
    self->unk_170 = 3458.0f;
    self->unk_174 = 0.2f;
    self->unk_16C |= 1;
    FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    self->actionFunc = func_80AC0D2C;
}

void func_80AC0AC8(EnTwig* self, PlayState* play) {
    static Vec3fCtor D_80AC10D0(0.0f, 0.0f, 1.0f);
    Player* player = GET_PLAYER(play);
    Plane sp4C;
    Vec3f sp40;

    if (play->sCurrentRing == RACERING_GET_PARAM_FE0(&self->dyna.actor)) {
        if (self->unk_17A == 5) {
            self->dyna.actor.shape.rot.z += 0x2000;
            self->unk_17A = 0;
        } else {
            self->unk_17A++;
        }
    }
    FUN_0024a378(&self->dyna.actor.world.pos, &D_80AC10D0, &self->dyna.actor.shape.rot, &sp4C);
    if ((play->sCurrentRing == RACERING_GET_PARAM_FE0(&self->dyna.actor)) &&
        FUN_001d8ce4(sp4C.normal.x, sp4C.normal.y, sp4C.normal.z, sp4C.originDist, &self->unk_180,
                     FUN_0022323c(player, PLAYER_BODYPART_WAIST), &sp40, 0)) {
        if (Math3D_Vec3fDistSq(&self->dyna.actor.world.pos, &sp40) <= SQ(self->dyna.actor.scale.x * 0.345f * 40.0f)) {
            func_80AC0CC4(self, play);
            return;
        }
    } else {
        if (self->dyna.actor.xyzDistToPlayerSq <= SQ((self->dyna.actor.scale.x * 40.0f) + 40)) {
            FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        } else {
            FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
        }
        if (self->dyna.actor.xyzDistToPlayerSq >= (self->dyna.actor.scale.x * 10.0f * 40.0f * 40.0f)) {
            self->dyna.actor.shape.rot.y = self->dyna.actor.yawTowardsPlayer;
            self->dyna.actor.world.rot.y = self->dyna.actor.yawTowardsPlayer;
        }
    }
    Math_Vec3f_Copy(&self->unk_180, FUN_0022323c(player, PLAYER_BODYPART_WAIST));
}

void func_80AC0D2C(EnTwig* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_SmoothStepToF(&self->dyna.actor.world.pos.x, FUN_0022323c(player, PLAYER_BODYPART_WAIST)->x, 0.5f, 100.0f,
                       0.01f);
    Math_SmoothStepToF(&self->dyna.actor.world.pos.y, FUN_0022323c(player, PLAYER_BODYPART_WAIST)->y, 0.5f, 100.0f,
                       0.01f);
    Math_SmoothStepToF(&self->dyna.actor.world.pos.z, FUN_0022323c(player, PLAYER_BODYPART_WAIST)->z, 0.5f, 100.0f,
                       0.01f);
    self->dyna.actor.shape.rot.z += TRUNCF_BINANG(self->unk_170 * (2.0f / 3));
    self->dyna.actor.scale.x -= self->unk_174 * (2.0f / 3);
    if (self->dyna.actor.scale.x < 0.0f) {
        Actor_SetScale(&self->dyna.actor, 0.0f);
    } else {
        Actor_SetScale(&self->dyna.actor, self->dyna.actor.scale.x);
    }
    if (self->dyna.actor.scale.x <= 0.0f) {
        static Vec3fCtor sKiraVel(0.0f, -0.05f, 0.0f);
        static Vec3fCtor sKiraAccel(0.0f, -0.025f, 0.0f);
        static Color_RGBA8 sColorWhite = { 255, 255, 255, 130 };
        static Color_RGBA8 sColorYellow = { 255, 255, 0, 0 };
        s32 j;
        Vec3f sp6C;

        for (j = 0; j < 7; j++) {
            sp6C.x = (FUN_001e8770() * 10.0f) + self->dyna.actor.world.pos.x;
            sp6C.y = (FUN_001e8770() * 10.0f) + self->dyna.actor.world.pos.y;
            sp6C.z = (FUN_001e8770() * 10.0f) + self->dyna.actor.world.pos.z;
            EffectSsKirakira_SpawnDispersed(play, &sp6C, &sKiraVel, &sKiraAccel, &sColorWhite, &sColorYellow, 1000,
                                            (s32)(Rand_ZeroOne() * 10.0f) + 20);
        }
        Audio_PlaySfx(NA_SE_SY_GET_ITEM);
        play->minigamePoints--;
        play->sRingNotCollected[RACERING_GET_PARAM_FE0(&self->dyna.actor)] = true;
        if (play->sCurrentRing == RACERING_GET_PARAM_FE0(&self->dyna.actor)) {
            s32 i;

            for (i = 0; i < play->sRingCount; i++) {
                if (!play->sRingNotCollected[i]) {
                    play->sCurrentRing = i;
                    break;
                }
            }
            if (i == play->sRingCount) {
                play->sCurrentRing = -1;
            }
        }
        Actor_Kill(&self->dyna.actor);
        return;
    }
    self->unk_170 += 120.0f / 0x10000;
    self->unk_174 += 0.1f;
}
}
