/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's read of the
 * snapper's current frame, FUN_004d19ec, which func_80A2855C calls once into a local where mm reads
 * snapperSkelAnime.unk_3C.curFrame three times. func_80A28618 is static because MM3D inlines it. func_80A282C8 keeps
 * kicking up dust while unk_29E > 23 (mm: >= 16, the count scaled to 30 frames a second) and inlines func_80A28378
 * (static). func_80A27970 (NON_MATCHING) builds mm's D_80A2977C as a function-local static, and the splash takes
 * its y from floorHeight (mm: depthInWater + world.pos.y, the height it compares with). func_80A27DD8
 * (NON_MATCHING) multiplies the dust's y offset as radius * sine (mm: sine * radius).
 * func_80A28D0C updates with FUN_004cfab0 and inlines func_80A28D80; its spin is 0x555 and 0xAAB
 * (mm's 0x800 and 0x1000, times 2/3, rounded).
 * func_80A2966C draws with MM3D's SkelAnime_DrawOpa (the model matrix, and no Gfx_SetupDL25_Opa).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

#ifdef NON_MATCHING
// 33 words off before linking (31 once the guard calls link): the game keeps sp9C.x's sum in s0 behind an extra vmov
// and stores it at once; armcc sums in s1 and stores it a step later, which moves the rest of the loop by a word.
// Either operand order gives the same.
void func_80A27970(EnBigpamet* self, PlayState* play2) {
    static Vec3fCtor D_80A2977C(0.0f, 1.0f, 0.0f);
    Vec3f sp9C;
    f32 temp_fs1 = self->actor.depthInWater + self->actor.world.pos.y;
    s32 bgId;
    s32 i;
    s16 temp_s0;
    f32 temp_fs0;
    CollisionPoly* sp84;
    PlayState* play = play2;

    for (i = 0; i < 2; i++) {
        temp_fs0 = Rand_ZeroFloat(30.0f) + 30.0f;
        temp_s0 = Rand_Next() >> 0x10;

        sp9C.x = (Math_SinS(temp_s0) * temp_fs0) + self->actor.world.pos.x;
        sp9C.y = Rand_ZeroFloat(10.0f) + self->actor.floorHeight + 8.0f;
        sp9C.z = (Math_CosS(temp_s0) * temp_fs0) + self->actor.world.pos.z;

        if (BgCheck_EntityRaycastFloor5_2(play, &play->colCtx, &sp84, &bgId, &self->actor, &sp9C) < temp_fs1) {
            CopyF32(&sp9C.y, &self->actor.floorHeight);
            EffectSsGSplash_Spawn(play, &sp9C, NULL, NULL, 0, Rand_S16Offset(1000, 200));
        } else {
            func_800B12F0(play, &sp9C, &D_80A2977C, &gZeroVec3f, Rand_S16Offset(950, 100), Rand_S16Offset(10, 10), 20);
        }
    }
}
#endif

static void func_80A28378(EnBigpamet* self) {
    self->actor.parent->params = GEKKO_INIT_SNAPPER;
    self->actor.speed = 0.0f;
    self->actionFunc = func_80A283A0;
}

void func_80A282C8(EnBigpamet* self, PlayState* play) {
    if (Math_SmoothStepToF(&self->actor.world.pos.y, self->actor.floorHeight, 0.7f, 30.0f, 10.0f) < 1.0f) {
        self->unk_29E--;
        if (self->unk_29E > 23) {
            func_80A27970(self, play);
        }
        if (self->unk_29E == 0) {
            func_80A28378(self);
        }
    } else {
        func_80A27970(self, play);
    }
}

static void func_80A28618(EnBigpamet* self) {
    self->actor.draw = func_80A2966C;
    self->unk_CD8 = 0.5f;
    self->actor.speed = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_CUTTER_ON);
    self->actionFunc = func_80A2866C;
}

void func_80A2855C(EnBigpamet* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        func_80A28618(self);
    } else {
        f32 curFrame = FUN_004d19ec(&self->snapperSkelAnime);

        if (curFrame > 2.0f) {
            self->unk_CD8 = 1.5f - ((curFrame - 2.0f) * 0.23333333f);
            self->unk_CD4 = 1.5f - ((curFrame - 2.0f) * 0.083333336f);
        } else {
            self->unk_CD4 = self->unk_CD8 = (0.25f * curFrame) + 1.0f;
        }
    }
}

#ifdef NON_MATCHING
// 24 words off: VFP register allocation (the game keeps the wall sine and cosine in s20 and s19 and 50.0f in s22;
// armcc in s22, s21 and s20) and play in r6 (armcc: r7).
void func_80A27DD8(EnBigpamet* self, PlayState* play) {
    s32 i;
    Vec3f pos;
    Vec3f sp8C;
    f32 temp_fs0;
    f32 temp_fs4;
    f32 temp_fs5;
    s16 temp_s0;

    temp_fs4 = Math_SinS(self->actor.wallYaw + 0x4000);
    temp_fs5 = Math_CosS(self->actor.wallYaw + 0x4000);

    sp8C.x = Math_SinS(self->actor.wallYaw + 0x8000) * 50.0f + self->actor.world.pos.x;
    sp8C.y = self->actor.world.pos.y;
    sp8C.z = (Math_CosS(self->actor.wallYaw + 0x8000) * 50.0f) + self->actor.world.pos.z;

    sp8C.x += (self->actor.world.pos.x - sp8C.x) * 0.3f;
    sp8C.z += (self->actor.world.pos.z - sp8C.z) * 0.3f;

    for (i = 0; i < 4; i++) {
        temp_fs0 = Rand_ZeroFloat(60.0f) + 50.0f;
        temp_s0 = Rand_Next() >> 0x11;

        pos.x = (Math_CosS(temp_s0) * temp_fs0 * temp_fs4) + sp8C.x;
        pos.y = (temp_fs0 * Math_SinS(temp_s0)) + sp8C.y;
        pos.z = (Math_CosS(temp_s0) * temp_fs0 * temp_fs5) + sp8C.z;

        func_800B12F0(play, &pos, &gZeroVec3f, &gZeroVec3f, Rand_S16Offset(950, 100), Rand_S16Offset(20, 10), 20);
    }
}
#endif

static void func_80A28D80(EnBigpamet* self) {
    self->actor.draw = func_80A2966C;
    self->actor.speed = 0.0f;
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->unk_CD8 = 0.0f;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = func_80A28DC0;
}

void func_80A28D0C(EnBigpamet* self, PlayState* play) {
    FUN_004cfab0(&self->snapperSkelAnime);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_HIPLOOP_LAND);
        func_80A27FE8(self, play);
        func_80A28D80(self);
    }
    self->actor.shape.rot.x += 0x555;
    self->actor.shape.rot.z += 0xAAB;
}

void func_80A2966C(Actor* thisx, PlayState* play) {
    EnBigpamet* self = (EnBigpamet*)thisx;

    SkelAnime_DrawOpa(&self->spikedSnapperSkelAnime, &self->actor.modelMtx, (void*)EnBigpamet_OverrideLimbDraw1,
                      EnBigpamet_PostLimbDraw1, &self->actor, 0);
    func_80A292A8(self, play);
}
}
