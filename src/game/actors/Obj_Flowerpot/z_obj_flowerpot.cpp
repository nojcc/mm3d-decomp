/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Flowerpot/z_obj_flowerpot.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * - The file's data is MM3D's: the collider's spheres are Spheref (MM3D's ColliderJntSphElementDimInit) and the
 *   second sphere's limb is 0 (mm's 1); D_80A1D408 is func_80A1BA04's, built on first use (a guarded function-local
 *   static); the eight sway matrices D_80A1D838 are MM3D's 3x4 MtxF.
 * - mm's file-level D_80A1D3F8, D_80A1D3FC, D_80A1D400 and D_80A1D404 live in PlayState (0xCDD4..0xCDDA, under the
 *   same names); ObjFlowerpot_Init keeps play in the actor (play) for func_80A1CD10, which has only `self`.
 * - The actor draws MM3D models: ObjFlowerpot_Init makes two (func_003B9C2C, models 1 and 3) and
 *   ObjFlowerpot_Destroy frees them (func_0048E654). ObjFlowerpot_Init and func_80A1BA04 set up a matrix of their own
 *   (FUN_001f0738, mm's Matrix_SetTranslateRotateYXZ), which Collider_UpdateSpheres takes as a third argument.
 * - The debris passes EffectSsKakera_Spawn a model index (2 for object_flowerpot_DL_0015B0, 0 for
 *   object_flowerpot_DL_0014F0) where mm passes a display list.
 * - Frame counts are x1.5 for 30 fps: unk_1E8 64 -> 96.
 * - CollisionCheck_SetOC is FUN_002130a4; Math_Vec3f_Sum is FUN_001ee1dc.
 * - ObjFlowerpot_Init also sets bit 3 of the actor's byte at 0x20 (unk_020).
 * func_80A1B914, func_80A1B994, func_80A1B9CC, func_80A1BA04, func_80A1C554, func_80A1C5E8, func_80A1C62C,
 * func_80A1CBF8 and func_80A1CD10 are static: MM3D inlines them. func_80A1C818 is inlined into ObjFlowerpot_Init but
 * called out of line (0x3119A4) by func_80A1CC0C.
 * ObjFlowerpot_Draw (0x4BE518) draws MM3D models and is not in C (nor mm's func_80A1B840, which only it uses);
 * the profile is left out: nothing places it yet.
 * The functions that do not match yet are NON_MATCHING: the file's context, which keeps every static of the file in
 * its .data at the game's offsets.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Flowerpot/z_obj_flowerpot.h"

extern "C" {

void ObjFlowerpot_Init(Actor* thisx, PlayState* play);
void ObjFlowerpot_Destroy(Actor* thisx, PlayState* play2);
void ObjFlowerpot_Update(Actor* thisx, PlayState* play2);
void ObjFlowerpot_Draw(Actor* thisx, PlayState* play);

void func_80A1B3D0(void);
void func_80A1BA44(ObjFlowerpot* self, PlayState* play);
void func_80A1BD80(ObjFlowerpot* self, PlayState* play);
void func_80A1C0FC(ObjFlowerpot* self, PlayState* play);
void func_80A1C328(ObjFlowerpot* self, PlayState* play);
void func_80A1C818(ObjFlowerpot* self);
void func_80A1C838(ObjFlowerpot* self, PlayState* play);
static void func_80A1CBF8(ObjFlowerpot* self);
void func_80A1CC0C(ObjFlowerpot* self, PlayState* play);
static void func_80A1CD10(ObjFlowerpot* self);
void func_80A1CEF4(ObjFlowerpot* self, PlayState* play);

u32 D_80A1D830;
MtxF D_80A1D838[8];
s16 D_80A1DA38;
s16 D_80A1DA3A;
s16 D_80A1DA3C;
s16 D_80A1DA3E;
s16 D_80A1DA40;

static ColliderJntSphElementInit sJntSphElementsInit[2] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0x00400000, 0x00, 0x02 },
            { 0x05CBFFBE, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 0, { { 0, 100, 0 }, 12 }, 100 },
    },
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0x00000000, 0x00, 0x00 },
            { 0x0580C71C, 0x00, 0x00 },
            ATELEM_NONE | ATELEM_SFX_NORMAL,
            ACELEM_ON,
            OCELEM_NONE,
        },
        { 0, { { 0, 300, 0 }, 12 }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphElementsInit),
    sJntSphElementsInit,
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32_DIV1000(gravity, -2000, ICHAIN_CONTINUE),  ICHAIN_F32_DIV1000(terminalVelocity, -20000, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_CONTINUE),    ICHAIN_F32(cullingVolumeDistance, 1600, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE), ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// MM3D's sway matrices are 3x4. The game computes the eight products in another order and interleaves the
// matrix stores differently (ptr[0], ptr[4], ptr[1], ...); about 107 words differ.
void func_80A1B3D0(void) {
    s32 i;
    s32 pad;
    f32 spB4;
    f32* ptr;
    f32 spAC;
    f32 spA8;
    f32 tempf1;
    f32 tempf2;
    f32 tempf3;
    f32 tempf4;
    f32 tempf5;
    f32 sp74[8];
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f0;
    f32 temp_f30;

    D_80A1DA38 += 70;
    D_80A1DA3A += 300;
    D_80A1DA3C += 700;
    D_80A1DA3E += 1300;
    D_80A1DA40 += 8900;

    temp_f28 = Math_SinS(D_80A1DA38);
    spB4 = Math_SinS(D_80A1DA3A);
    temp_f30 = Math_SinS(D_80A1DA3C);
    spAC = Math_SinS(D_80A1DA3E);
    spA8 = Math_SinS(D_80A1DA40);
    temp_f26 = Math_CosS(D_80A1DA38);
    temp_f20 = Math_CosS(D_80A1DA3A);
    temp_f22 = Math_CosS(D_80A1DA3C);
    temp_f24 = Math_CosS(D_80A1DA3E);
    temp_f0 = Math_CosS(D_80A1DA40);

    sp74[0] = (temp_f28 - temp_f20) * temp_f30 * temp_f26 * temp_f28 * 0.0012f;
    sp74[1] = (spB4 - temp_f22) * spAC * temp_f20 * temp_f28 * 0.0012f;
    sp74[2] = (temp_f30 - temp_f24) * temp_f22 * temp_f28 * temp_f26 * 0.0012f;
    sp74[3] = (spAC - temp_f20) * temp_f24 * spB4 * temp_f26 * 0.0012f;
    sp74[4] = (temp_f28 - temp_f22) * temp_f28 * spB4 * spA8 * 0.0013f;
    sp74[5] = (spB4 - temp_f24) * temp_f30 * spAC * spA8 * 0.0013f;
    sp74[6] = (temp_f30 - temp_f26) * temp_f26 * temp_f20 * temp_f0 * 0.0013f;
    sp74[7] = (spAC - temp_f20) * temp_f22 * temp_f24 * temp_f0 * 0.0013f;

    for (i = 0; i < ARRAY_COUNT(D_80A1D838); i++) {
        ptr = &D_80A1D838[i].mf[0][0];

        tempf1 = sp74[(i + 0) & 7];
        tempf2 = sp74[(i + 1) & 7];
        tempf3 = sp74[(i + 2) & 7];
        tempf4 = sp74[(i + 3) & 7];
        tempf5 = sp74[(i + 4) & 7];

        ptr[0] = sp74[1] * 0.2f;
        ptr[1] = tempf1;
        ptr[2] = tempf2;
        ptr[3] = 0.0f;

        ptr[4] = tempf3;
        ptr[5] = sp74[0];
        ptr[6] = tempf3;
        ptr[7] = 0.0f;

        ptr[8] = tempf4;
        ptr[9] = tempf5;
        ptr[10] = sp74[3] * 0.2f;
        ptr[11] = 0.0f;
    }
}
#endif

static void func_80A1B914(ObjFlowerpot* self, PlayState* play) {
    if (!(self->unk_1EA & 4)) {
        s32 temp_v0 = func_800A8150(ENOBJFLOWERPOT_GET_3F(&self->actor));

        if (temp_v0 >= 0) {
            s32 params = ENOBJFLOWERPOT_GET_7F00(&self->actor);

            Item_DropCollectible(play, &self->actor.world.pos, temp_v0 | (params << 8));
            self->unk_1EA |= 4;
        }
    }
}

static void func_80A1B994(ObjFlowerpot* self, PlayState* play) {
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_POT_BROKEN);
}

static void func_80A1B9CC(ObjFlowerpot* self, PlayState* play) {
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_PLANT_BROKEN);
}

static void func_80A1BA04(ObjFlowerpot* self, Vec3f* arg1) {
    static Vec3fCtor D_80A1D408(0.0f, 20.0f, 0.0f);
    MtxF mtx;

    FUN_001f0738(&mtx, self->actor.world.pos, &self->actor.shape.rot);
    FUN_00224540(arg1, &mtx, &D_80A1D408);
}

#ifdef NON_MATCHING
// Stack layout: the game's frame is 8 bytes larger and puts spC4 at sp+60 and spB8 at sp+72.
void func_80A1BA44(ObjFlowerpot* self, PlayState* play) {
    s32 i;
    Vec3f spD0;
    Vec3f spC4;
    Vec3f spB8;
    f32 temp_f0;
    f32 temp_f20;
    s16 phi_s3;
    s32 phi_s0;
    s32 phi_s1;

    CopyF32(&spD0.x, &self->actor.world.pos.x);
    CopyF32(&spD0.y, &self->actor.world.pos.y);
    CopyF32(&spD0.z, &self->actor.world.pos.z);

    for (i = 0, phi_s3 = 0; i < 18; i++, phi_s3 += 0xE38) {
        temp_f20 = (Rand_ZeroOne() * 8.0f) + 2.0f;

        spC4.x = Math_SinS((s32)(Rand_ZeroOne() * 3640.0f) + phi_s3) * temp_f20;
        spC4.y = Rand_ZeroOne() * 30.0f;
        spC4.z = Math_CosS((s32)(Rand_ZeroOne() * 3640.0f) + phi_s3) * temp_f20;

        spB8.x = spC4.x * 0.27f;
        spB8.y = (Rand_ZeroOne() * 6.0f) + 2.6f + ((30.0f - spC4.y) * 0.2f);
        spB8.z = spC4.z * 0.27f;

        FUN_001ee1dc(&spC4, &spD0, &spC4);

        temp_f0 = Rand_ZeroOne();
        if (temp_f0 < 0.2f) {
            phi_s0 = 32;
            phi_s1 = 0;
        } else if (temp_f0 < 0.6f) {
            phi_s0 = 65;
            phi_s1 = 1;
        } else {
            phi_s0 = 64;
            phi_s1 = 0;
        }

        EffectSsKakera_Spawn(play, &spC4, &spB8, &spC4, -600, phi_s0, 30, 0, 0, (Rand_ZeroOne() * 12.0f) + 16.6f,
                             phi_s1, 0, 35, -1, OBJECT_FLOWERPOT, 2);
    }

    spD0.y += 20.0f;

    func_800BBFB0(play, &spD0, 30.0f, 2, 20, 50, 1);
    func_800BBFB0(play, &spD0, 30.0f, 2, 10, 80, 1);
    func_800BBFB0(play, &spD0, 30.0f, 1, 10, 40, 1);
}

// Constant hoisting: the game keeps 42 (life) in fp and reloads OBJECT_FLOWERPOT each iteration.
void func_80A1BD80(ObjFlowerpot* self, PlayState* play) {
    s32 i;
    Vec3f spC8;
    Vec3f spBC;
    Vec3f spB0;
    f32 temp_f20;
    s16 phi_s1;
    s32 phi_s0;

    CopyF32(&spC8.x, &self->actor.world.pos.x);
    CopyF32(&spC8.y, &self->actor.world.pos.y);
    CopyF32(&spC8.z, &self->actor.world.pos.z);

    for (i = 0, phi_s1 = 0; i < 14; i++, phi_s1 += 0x1249) {
        temp_f20 = (Rand_ZeroOne() * 8.0f) + 2.0f;

        spBC.x = Math_SinS((s32)(Rand_ZeroOne() * 4681.0f) + phi_s1) * temp_f20;
        spBC.y = Rand_ZeroOne() * 20.0f;
        spBC.z = Math_CosS((s32)(Rand_ZeroOne() * 4681.0f) + phi_s1) * temp_f20;

        spB0.x = spBC.x * 0.17f;
        spB0.y = (Rand_ZeroOne() * 5.0f) + 1.4f;
        spB0.z = spBC.z * 0.17f;

        FUN_001ee1dc(&spBC, &spC8, &spBC);

        if (Rand_ZeroOne() < 0.2f) {
            phi_s0 = 64;
        } else {
            phi_s0 = 32;
        }

        EffectSsKakera_Spawn(play, &spBC, &spB0, &spBC, -240, phi_s0, 40, 0, 0, (Rand_ZeroOne() * 20.0f) + 10.6f, 0, 0,
                             42, -1, OBJECT_FLOWERPOT, 2);
    }

    spBC.y = self->actor.world.pos.y + self->actor.depthInWater;

    for (phi_s1 = 0, i = 0; i < 4; i++, phi_s1 += 0x4000) {
        spBC.x = self->actor.world.pos.x + (Math_SinS((s32)(Rand_ZeroOne() * 7200.0f) + phi_s1) * 15.0f);
        spBC.z = self->actor.world.pos.z + (Math_CosS((s32)(Rand_ZeroOne() * 7200.0f) + phi_s1) * 15.0f);
        EffectSsGSplash_Spawn(play, &spBC, NULL, NULL, 0, 200);
    }

    CopyF32(&spBC.x, &self->actor.world.pos.x);
    CopyF32(&spBC.z, &self->actor.world.pos.z);
    EffectSsGSplash_Spawn(play, &spBC, NULL, NULL, 0, 350);
    EffectSsGRipple_Spawn(play, &spBC, 150, 650, 0);
}

// VFP register numbering of the hoisted constants (the game puts 18.0f in s21 and 2.0f in s25), and the game takes
// world.pos's address in r0 where armcc reuses r4 (self).
void func_80A1C0FC(ObjFlowerpot* self, PlayState* play) {
    Vec3f spC4;
    Vec3f spB8;
    Vec3f spAC;
    f32 temp_f20;
    s16 phi_s0;
    s32 i;

    func_80A1BA04(self, &spC4);

    for (i = 0, phi_s0 = 0; i < 10; i++, phi_s0 += 0x1999) {
        temp_f20 = (Rand_ZeroOne() * 18.0f) + 2.0f;

        spB8.x = Math_SinS((s32)(Rand_ZeroOne() * 6553.0f) + phi_s0) * temp_f20;
        spB8.y = Rand_ZeroOne() * 15.0f;
        spB8.z = Math_CosS((s32)(Rand_ZeroOne() * 6553.0f) + phi_s0) * temp_f20;

        spAC.x = spB8.x * 0.23f;
        spAC.y = (Rand_ZeroOne() * 8.0f) + 1.5f;
        spAC.z = spB8.z * 0.23f;

        FUN_001ee1dc(&spB8, &spC4, &spB8);
        EffectSsKakera_Spawn(play, &spB8, &spAC, &spB8, -100, 64, 40, 0, 0, (Rand_ZeroOne() * 16.0f) + 14.0f, 0, 0, 80,
                             -1, OBJECT_FLOWERPOT, 0);
    }
}

// As func_80A1C0FC: VFP register numbering of the hoisted constants, and world.pos's address in r4.
void func_80A1C328(ObjFlowerpot* self, PlayState* play) {
    Vec3f spC4;
    Vec3f spB8;
    Vec3f spAC;
    f32 temp_f20;
    s16 phi_s0;
    s32 i;

    func_80A1BA04(self, &spC4);

    for (i = 0, phi_s0 = 0; i < 10; i++, phi_s0 += 0x1999) {
        temp_f20 = (Rand_ZeroOne() * 18.0f) + 2.0f;

        spB8.x = Math_SinS((s32)(Rand_ZeroOne() * 6553.0f) + phi_s0) * temp_f20;
        spB8.y = Rand_ZeroOne() * 15.0f;
        spB8.z = Math_CosS((s32)(Rand_ZeroOne() * 6553.0f) + phi_s0) * temp_f20;

        spAC.x = spB8.x * 0.18f;
        spAC.y = (Rand_ZeroOne() * 4.0f) + 1.2f;
        spAC.z = spB8.z * 0.18f;

        FUN_001ee1dc(&spB8, &spC4, &spB8);
        EffectSsKakera_Spawn(play, &spB8, &spAC, &spB8, -80, 64, 44, 0, 0, (Rand_ZeroOne() * 16.0f) + 14.0f, 0, 0, 80,
                             -1, OBJECT_FLOWERPOT, 0);
    }
}
#endif

static void func_80A1C554(ObjFlowerpot* self) {
    if ((self->actor.projectedPos.z < 455.0f) && (self->actor.projectedPos.z > -10.0f)) {
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.shape.shadowScale = 1.9f;
        if (self->actor.projectedPos.z < 255.0f) {
            self->actor.shape.shadowAlpha = 200;
        } else {
            self->actor.shape.shadowAlpha = 455 - (s32)self->actor.projectedPos.z;
        }
    } else {
        self->actor.shape.shadowDraw = NULL;
    }
}

static void func_80A1C5E8(ObjFlowerpot* self, PlayState* play) {
    Actor_UpdateBgCheckInfo(play, &self->actor, 18.0f, 15.0f, 0.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
}

static void func_80A1C62C(ObjFlowerpot* self, PlayState* play) {
    if (!(self->unk_1EA & 4) && (play->roomNum != self->unk_1EC)) {
        self->unk_1EA |= 4;
    }
}

#ifdef NON_MATCHING
// Register choice: the game reaches PlayState's D_80A1D400/D_80A1D404 from play + 0xCD00 and gameplayFrames from
// play + 0xC000 (armcc the other way round), and keeps r0 free through the inlined func_80A1C818's stores.
void ObjFlowerpot_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjFlowerpot* self = (ObjFlowerpot*)thisx;
    MtxF mtx;
    s32 i;
    s32 j;

    Actor_ProcessInitChain(&self->actor, sInitChain);

    self->play = play;
    self->model1 = func_003B9C2C(&self->actor, play, 1, 1);
    self->model3 = func_003B9C2C(&self->actor, play, 3, 1);

    if (self->actor.shape.rot.y == 0) {
        self->actor.shape.rot.y = self->actor.world.rot.y = Rand_Next() >> 0x10;
    }

    Collider_InitJntSph(play, &self->collider);
    Collider_SetJntSph(play, &self->collider, &self->actor, &sJntSphInit, self->colliderElements);
    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    FUN_001f0738(&mtx, self->actor.home.pos, &self->actor.shape.rot);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            mtx.mf[i][j] *= 0.1f;
        }
    }
    Collider_UpdateSpheres(0, &self->collider, &mtx);
    Collider_UpdateSpheres(1, &self->collider, &mtx);

    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->unk_1EC = self->actor.room;
    func_80A1C818(self);

    if (play->D_80A1D404) {
        D_80A1DA38 = Rand_Next() >> 0x10;
        D_80A1DA3A = Rand_Next() >> 0x10;
        D_80A1DA3C = Rand_Next() >> 0x10;
        D_80A1DA3E = Rand_Next() >> 0x10;
        D_80A1DA40 = Rand_Next() >> 0x10;
        play->D_80A1D404 = false;
        func_80A1B3D0();
        D_80A1D830 = play->gameplayFrames;
    }
    self->unk_1EB = play->D_80A1D400 & 7;
    play->D_80A1D400++;
    self->actor.unk_020[0] |= 8;
}
#endif

void ObjFlowerpot_Destroy(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    ObjFlowerpot* self = (ObjFlowerpot*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    func_0048E654(&self->model1);
    func_0048E654(&self->model3);
}

void func_80A1C818(ObjFlowerpot* self) {
    self->actionFunc = func_80A1C838;
    self->unk_1EA |= 1;
}

#ifdef NON_MATCHING
// self is copied into a second register for the inlined func_80A1B914, which moves the allocation throughout.
void func_80A1C838(ObjFlowerpot* self, PlayState* play) {
    s32 pad;

    if (Actor_HasParent(&self->actor, play)) {
        func_80A1CBF8(self);
        self->actor.room = -1;
        self->actor.colChkInfo.mass = 180;
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        if (func_800A817C(ENOBJFLOWERPOT_GET_3F(&self->actor))) {
            func_80A1B914(self, play);
        }

        //! @bug: This function should only pass Player*: it uses *(this + 0x153), which is meant to be
        //! player->currentMask, but in this case is garbage in the collider
        Player_PlaySfx((Player*)&self->actor, NA_SE_PL_PULL_UP_POT);
    } else if ((self->actor.bgCheckFlags & BGCHECKFLAG_WATER) && (self->actor.depthInWater > 19.0f)) {
        if (!(self->unk_1EA & 2)) {
            func_80A1B914(self, play);
            func_80A1C328(self, play);
            func_80A1B9CC(self, play);
            self->unk_1EA |= 2;
        }
        func_80A1BD80(self, play);
        func_80A1B994(self, play);
        Actor_Kill(&self->actor);
    } else if ((self->collider.elements[0].base.acElemFlags & ACELEM_HIT) &&
               (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 0x058BFFBC)) {
        if (!(self->unk_1EA & 2)) {
            func_80A1B914(self, play);
            func_80A1C0FC(self, play);
            func_80A1B9CC(self, play);
            self->unk_1EA |= 2;
        }
        func_80A1BA44(self, play);
        func_80A1B994(self, play);
        Actor_Kill(&self->actor);
    } else {
        if (self->collider.elements[1].base.acElemFlags & ACELEM_HIT) {
            if (!(self->unk_1EA & 2)) {
                self->unk_1EA |= 2;
                self->collider.elements[1].base.acElemFlags &= ~ACELEM_ON;
                func_80A1C0FC(self, play);
                func_80A1B914(self, play);
                func_80A1B9CC(self, play);
            }
        }

        if (self->unk_1EA & 1) {
            Actor_MoveWithGravity(&self->actor);
            func_80A1C5E8(self, play);
            if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
                if (self->actor.colChkInfo.mass == MASS_IMMOVABLE) {
                    if (DynaPoly_GetActor(&play->colCtx, self->actor.floorBgId) == NULL) {
                        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                        self->unk_1EA &= ~0x1;
                    }
                } else if (Math3D_Vec3fDistSq(&self->actor.world.pos, &self->actor.prevPos) < 0.01f) {
                    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
                }
            }
        }

        if (!(self->collider.base.ocFlags1 & OC1_TYPE_PLAYER) && (self->actor.xzDistToPlayer > 28.0f)) {
            self->collider.base.ocFlags1 |= OC1_TYPE_PLAYER;
        }

        self->collider.base.acFlags &= ~AC_HIT;

        if (self->actor.xzDistToPlayer < 600.0f) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);

            if (self->actor.xzDistToPlayer < 180.0f) {
                FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

                if (self->actor.xzDistToPlayer < 100.0f) {
                    s16 temp_v0_3 = self->actor.yawTowardsPlayer - GET_PLAYER(play)->actor.world.rot.y;

                    if (ABS_ALT(temp_v0_3) >= 0x5556) {
                        Actor_OfferGetItem(&self->actor, play, GI_NONE, 36.0f, 30.0f);
                    }
                }
            }
        }
    }
}
#endif

static void func_80A1CBF8(ObjFlowerpot* self) {
    self->actionFunc = func_80A1CC0C;
}

#ifdef NON_MATCHING
// The game calls func_80A1C818 out of line here (armcc inlines it), and keeps r0 free through the room and
// ocFlags1 stores and the inlined func_80A1CD10's (register choice).
void func_80A1CC0C(ObjFlowerpot* self, PlayState* play) {
    s32 pad;

    func_80A1C62C(self, play);

    if (Actor_HasNoParent(&self->actor, play)) {
        self->actor.room = play->roomNum;
        if (fabsf(self->actor.speed) < 0.1f) {
            func_80A1C818(self);
            Player_PlaySfx(GET_PLAYER(play), NA_SE_PL_PUT_DOWN_POT);
            self->collider.base.ocFlags1 &= ~OC1_TYPE_PLAYER;
        } else {
            Actor_MoveWithGravity(&self->actor);
            func_80A1CD10(self);
        }
        func_80A1C5E8(self, play);
    } else {
        Vec3f sp30;
        s32 bgId;

        CopyF32(&sp30.x, &self->actor.world.pos.x);
        sp30.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&sp30.z, &self->actor.world.pos.z);
        self->actor.floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &sp30);
    }
}
#endif

static void func_80A1CD10(ObjFlowerpot* self) {
    f32 sp1C;

    self->actionFunc = func_80A1CEF4;
    self->unk_1E8 = 96;

    if (self->unk_1EA & 2) {
        sp1C = (Rand_ZeroOne() * 1.2f) - 1.1f;
        if (sp1C < -0.9f) {
            sp1C = -0.9f;
        }
        self->play->D_80A1D3F8 = sp1C * 8000.0f;
        self->play->D_80A1D3FC = ((Rand_ZeroOne() - 0.5f) * 3800.0f) * (fabsf(sp1C) + 0.1f);
        self->actor.shape.yOffset = -71.5f;
        self->actor.world.pos.y += 7.15f;
    } else {
        sp1C = (Rand_ZeroOne() - 0.78f) * 1.3f;
        if (sp1C < -0.78f) {
            sp1C = -0.78f;
        } else if (sp1C > 0.22000003f) {
            sp1C = 0.22000003f;
        }
        self->play->D_80A1D3F8 = sp1C * 6200.0f;
        self->play->D_80A1D3FC = (Rand_ZeroOne() - 0.5f) * 4200.0f;
        self->actor.shape.yOffset = -110.0f;
        self->actor.world.pos.y += 11.0f;
    }
}

#ifdef NON_MATCHING
// In the water branch the inlined func_80A1B994 sets r0 (play) after the other three argument registers, where the
// game sets it first.
void func_80A1CEF4(ObjFlowerpot* self, PlayState* play) {
    Actor* thisx = &self->actor;
    s32 sp28 = self->collider.elements[0].base.atElemFlags & ATELEM_HIT;

    if (sp28) {
        self->collider.elements[0].base.atElemFlags &= ~ATELEM_ON;
    }

    if (self->unk_1E8 > 0) {
        self->unk_1E8--;
    }

    func_80A1C62C(self, play);

    if ((thisx->bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH | BGCHECKFLAG_WALL)) || sp28 ||
        (self->unk_1E8 <= 0)) {
        if (!(self->unk_1EA & 2)) {
            func_80A1B914(self, play);
            func_80A1C0FC(self, play);
            func_80A1B9CC(self, play);
            self->unk_1EA |= 2;
        }
        func_80A1BA44(self, play);
        func_80A1B994(self, play);
        Actor_Kill(thisx);
        return;
    }

    if (thisx->bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
        if (!(self->unk_1EA & 2)) {
            func_80A1B914(self, play);
            func_80A1C328(self, play);
            func_80A1B9CC(self, play);
            self->unk_1EA |= 2;
        }
        func_80A1BD80(self, play);
        func_80A1B994(self, play);
        SoundSource_PlaySfxAtFixedWorldPos(play, &thisx->world.pos, 40, NA_SE_EV_DIVE_INTO_WATER_L);
        Actor_Kill(thisx);
        return;
    }

    Actor_MoveWithGravity(thisx);

    if (!(self->unk_1EA & 2)) {
        play->D_80A1D3F8 += TRUNCF_BINANG(thisx->shape.rot.x * -0.06f);
    } else {
        Math_StepToS(&play->D_80A1D3F8, 0, 80);
        Math_StepToS(&play->D_80A1D3FC, 0, 20);
    }

    thisx->shape.rot.x += play->D_80A1D3F8;
    thisx->shape.rot.y += play->D_80A1D3FC;

    func_80A1C5E8(self, play);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
}
#endif

#ifdef NON_MATCHING
// Register choice: armcc runs the inlined func_80A1C554 on a copy of self in r0 (one word longer, r0/r1 for r1/r2
// after it), where the game keeps self in r4 and sets r4 only after loading actionFunc.
void ObjFlowerpot_Update(Actor* thisx, PlayState* play2) {
    ObjFlowerpot* self = (ObjFlowerpot*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);

    func_80A1C554(self);

    if ((D_80A1D830 != play->gameplayFrames) && (play->roomType == ROOM_TYPE_NORMAL)) {
        func_80A1B3D0();
        D_80A1D830 = play->gameplayFrames;
    }
}
#endif
}
