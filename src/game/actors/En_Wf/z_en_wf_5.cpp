/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Wf/z_en_wf.c: func_80990C6C and func_8099408C, apart from their callers in the other
 * files. MM3D's differences: sAccel is built at run time on first use (Vec3fCtor; mm's is constant data); the
 * animations are indices; the block lasts 15 frames (mm's 10), set after the speed (mm: before it); and the yaw adds
 * unk_29E to the actor's own before the difference (mm takes one after the other). FUN_004f2f14 is mm's func_800B0F18,
 * FUN_00515538 its Animation_MorphToPlayOnce, FUN_0046bf8c its Animation_Change, FUN_00240c08 its
 * Animation_GetLastFrame; FUN_002f7d0c and FUN_002a4a60 are its func_809922B4 and func_809928CC. func_8099223C and
 * func_8099282C are inlined. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void func_80990C6C(EnWf* self, PlayState* play, s32 arg2) {
    static Vec3fCtor sAccel(0.0f, 0.1f, 0.0f);
    static Color_RGBA8 D_809942E8 = { 185, 140, 70, 255 };
    static Color_RGBA8 D_809942EC = { 255, 255, 255, 255 };
    s32 i;
    Vec3f pos;
    u32 floorType;
    Color_RGBA8* phi_s1;
    s16 phi_s6;

    if (self->actor.floorPoly != NULL) {
        floorType = SurfaceType_GetFloorType(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);

        if (floorType != FLOOR_TYPE_5) {
            if ((floorType == FLOOR_TYPE_15) || (floorType == FLOOR_TYPE_14)) {
                phi_s1 = &D_809942EC;
                phi_s6 = Rand_ZeroFloat(150.0f) + 350.0f;
                arg2 += 2;
            } else {
                phi_s1 = &D_809942E8;
                phi_s6 = Rand_ZeroFloat(100.0f) + 250.0f;
            }

            for (i = 0; i < arg2; i++) {
                pos.x = Rand_CenteredFloat(50.0f) + self->actor.world.pos.x;
                pos.y = Rand_ZeroFloat(5.0f) + self->actor.world.pos.y;
                pos.z = Rand_CenteredFloat(50.0f) + self->actor.world.pos.z;
                FUN_004f2f14(play, &pos, &gZeroVec3f, &sAccel, phi_s1, phi_s1, phi_s6, 5, Rand_ZeroFloat(5.0f) + 14.0f);
            }
        }
    }
}

static void func_8099223C(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    FUN_00515538(&self->skelAnime, EN_WF_ANIM_BACKFLIP, -3.0f);
    self->unk_2A0 = 0;
    self->actor.speed = -6.0f;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->actionFunc = FUN_002f7d0c;
}

static void func_8099282C(EnWf* self) {
    self->collider2.base.acFlags |= AC_ON;
    self->collider1.base.atFlags &= ~AT_ON;
    self->actor.speed = 0.0f;
    self->unk_2A0 = 15;
    FUN_0046bf8c(&self->skelAnime, EN_WF_ANIM_BLOCK, -1.0f, FUN_00240c08(&self->skelAnime, EN_WF_ANIM_BLOCK), 0.0f, 2,
                 -2.0f);
    self->actionFunc = FUN_002a4a60;
}

s32 func_8099408C(PlayState* play, EnWf* self) {
    Actor* temp_v0 = func_800BC270(play, &self->actor, 80.0f, 0x138B0);
    s16 temp_v1;

    if (temp_v0 != NULL) {
        temp_v1 = Actor_WorldYawTowardActor(&self->actor, temp_v0) - (self->actor.shape.rot.y + self->unk_29E);
        if (ABS_ALT(temp_v1) < 0x3000) {
            if (Rand_ZeroOne() < 0.5f) {
                func_8099223C(self);
            } else {
                func_8099282C(self);
            }
            return true;
        }
    }
    return false;
}
}
