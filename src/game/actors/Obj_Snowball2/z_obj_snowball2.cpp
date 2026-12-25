/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball2/z_obj_snowball2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - Init makes the actor model (func_003B9C2C) right after the init chain, func_80B39C78 is inlined, and it sets
 *   bit 3 of the byte at actor+0x20, which mm's Actor does not have.
 * - Destroy frees the model (func_0048E654) after the collider.
 * - D_80B3A91C holds model indices (9, 10, 11, 11) where mm's has display lists, as MM3D's EffectSsKakera_Spawn
 *   takes; D_80B3A92C is func_80B39108's, built on first use (Vec3fCtor; mm's is a constant global).
 * - func_800A817C and func_800B0E48 are FUN_00493a18 and FUN_004d7334.
 * - 30 frames a second: unk_1AC counts 6 (mm 4) in func_80B39F60, 90 (mm 60) in func_80B3A0D8 and 69 (mm 46) in
 *   func_80B3A498; func_80B3A0D8 draws the spins with FUN_00376320 (2 / 3 of mm's steps); the per-frame factors of
 *   func_80B39FA8 and func_80B3A13C are mm's to the power 2 / 3 (3.8f is 2.4351313f, 0.4f 0.5428835f, 0.8f
 *   0.8617738f, 0.65f 0.7503702f, 0.27f 0.4177430f, 0.96f 0.9731523f) and func_80B3A13C and func_80B3A500 turn
 *   by 2 / 3 of unk_1A8 and unk_1AA (STEP_30FPS); func_80B3A500's frame counts are 1.5 times mm's (30, 9, 15 for
 *   20, 6, 10), its speed factor is 0.7f to the power 2 / 3 (0.78837353f, in the game's literal pool), it scales the
 * velocity by FUN_00618758 of phi_f0 squared, and steps velocity and position by 2 / 3 of mm's.
 * - The sound ids are MM3D's.
 * func_80B38E20 is not here: MM3D's uses its own matrix calls (a 3x4 copy at 0x1FE8A0, 0x1F0738, and
 * Collider_UpdateSpheres with a matrix, 0x50D064), not all declared yet.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Obj_Snowball2/z_obj_snowball2.h"

extern "C" {

static ColliderJntSphElementInit sJntSphElementsInit[1] = {
    {
        {
            ELEM_MATERIAL_UNK0,
            { 0x00400000, 0x00, 0x02 },
            { 0x0583FFBE, 0x00, 0x00 },
            ATELEM_ON | ATELEM_SFX_NONE,
            ACELEM_ON,
            OCELEM_ON,
        },
        { 0, { { 0, 0, 0 }, 15 }, 100 },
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

Color_RGBA8 D_80B3A914 = { 250, 250, 250, 255 };

Color_RGBA8 D_80B3A918 = { 180, 180, 180, 255 };

// object_goroiwa's models: mm's object_goroiwa_DL_0072F0, object_goroiwa_DL_0077D0 and object_goroiwa_DL_007C60.
s32 D_80B3A91C[] = { 9, 10, 11, 11 };

static void func_80B38E88(ObjSnowball2* self, PlayState* play) {
    s32 temp_v0;

    if (self->unk_1AE == 0) {
        temp_v0 = func_800A8150(ENOBJSNOWBALL2_GET_3F(&self->actor));
        if (temp_v0 >= 0) {
            Item_DropCollectible(play, &self->actor.world.pos, (ENOBJSNOWBALL2_GET_7F00(&self->actor) << 8) | temp_v0);
            self->unk_1AE = 1;
        }
    }
}

void func_80B38EFC(ObjSnowball2* self, PlayState* play) {
    s32 pad;
    s32 i;
    Vec3f spA4;
    Vec3f sp98;
    Vec3f sp8C;
    f32 sp88 = self->actor.world.pos.y + (self->actor.shape.yOffset * self->actor.scale.y);

    for (i = 0; i < 2; i++) {
        sp8C.x = ((Rand_ZeroOne() * 30.0f) - 15.0f) + self->actor.world.pos.x;
        sp8C.y = ((Rand_ZeroOne() * 20.0f) - 10.0f) + sp88;
        sp8C.z = ((Rand_ZeroOne() * 30.0f) - 15.0f) + self->actor.world.pos.z;

        sp98.x = (Rand_ZeroOne() - 0.5f) * 1.6f;
        sp98.y = -1.5f;
        sp98.z = (Rand_ZeroOne() - 0.5f) * 1.6f;

        spA4.x = sp98.x * -0.06f;
        spA4.y = sp98.y * -0.06f;
        spA4.z = sp98.z * -0.06f;

        FUN_004d7334(play, &sp8C, &sp98, &spA4, &D_80B3A914, &D_80B3A918, (s32)(Rand_ZeroOne() * 40.0f) + 10,
                     (s32)(Rand_ZeroOne() * 30.0f) + 10);
    }
}

#ifdef NON_MATCHING
void func_80B39108(ObjSnowball2* self, PlayState* play) {
    static Vec3fCtor D_80B3A92C(0.0f, 0.3f, 0.0f);
    s32 phi_s5;
    s16 phi_s1;
    s32 phi_v0;
    s32 i;
    u32 temp;
    s32 temp_s3;
    Vec3f spDC;
    Vec3f spD0;
    f32 temp_f2;
    f32 spC8 = self->actor.world.pos.y + (self->actor.shape.yOffset * self->actor.scale.y);
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;

    for (i = 0, phi_s5 = 0; i < 11; i++, phi_s5 += (0x10000 / 11)) {
        temp_s3 = (s32)(Rand_ZeroOne() * 5957.0f) + phi_s5;

        if ((Rand_Next() >> 0x1E) == 0) {
            phi_s1 = 0x20;
        } else {
            phi_s1 = 0x40;
        }

        if ((i & 3) == 0) {
            phi_s1 |= 1;
        }

        temp_f0 = Rand_ZeroOne();
        temp_f20 = (1.0f - SQ(temp_f0)) * 12.0f;
        temp_f22 = Math_SinS(temp_s3);
        temp_f24 = Math_CosS(temp_s3);
        temp_f12 = (Rand_ZeroOne() * 1.6f) - 0.8f;
        temp_f2 = fabsf(temp_f12) * temp_f12;

        spDC.x = temp_f22 * 4.0f;
        spDC.y = (temp_f2 * 6.0f) + 9.0f;
        spDC.z = temp_f24 * 4.0f;

        spD0.x = (temp_f22 * temp_f20) + self->actor.world.pos.x;
        spD0.y = (temp_f2 * temp_f20) + spC8;
        spD0.z = (temp_f24 * temp_f20) + self->actor.world.pos.z;
        temp = Rand_Next();

        if ((i & 3) == 0) {
            phi_v0 = 1;
        } else {
            phi_v0 = 0;
        }

        EffectSsKakera_Spawn(play, &spD0, &spDC, &spD0, -300, phi_s1, 30, 0, 0, (temp >> 0x1D) + 8, phi_v0, 0, 50, -1,
                             OBJECT_GOROIWA, D_80B3A91C[i & 3]);

        spD0.x += (Rand_ZeroOne() - 0.5f) * 40.0f;
        spD0.y += (Rand_ZeroOne() - 0.3f) * 45.0f;
        spD0.z += (Rand_ZeroOne() - 0.5f) * 40.0f;

        FUN_004d7334(play, &spD0, &gZeroVec3f, &D_80B3A92C, &D_80B3A914, &D_80B3A918,
                     (s32)(Rand_ZeroOne() * 70.0f) + 10, (s32)(Rand_ZeroOne() * 100.0f) + 10);
    }
    spD0.y = (temp_f2 * temp_f20) + spC8;
}
#endif

static void func_80B39470(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;
    Vec3f sp58;
    s32 phi_s0;
    s32 i;

    sp58.y = self->actor.world.pos.y + self->actor.depthInWater;

    for (phi_s0 = 0, i = 0; i < 5; i++, phi_s0 += (0x10000 / 5)) {
        sp58.x = self->actor.world.pos.x + (Math_SinS((s32)(Rand_ZeroOne() * 7200.0f) + phi_s0) * 15.0f);
        sp58.z = self->actor.world.pos.z + (Math_CosS((s32)(Rand_ZeroOne() * 7200.0f) + phi_s0) * 15.0f);
        EffectSsGSplash_Spawn(play, &sp58, NULL, NULL, 0, 200);
    }

    CopyF32(&sp58.x, &self->actor.world.pos.x);
    CopyF32(&sp58.z, &self->actor.world.pos.z);
    EffectSsGSplash_Spawn(play, &sp58, NULL, NULL, 0, 300);
}

static void func_80B395C4(PlayState* play, Vec3f* arg1) {
    EffectSsGRipple_Spawn(play, arg1, 200, 700, 0);
}

static void func_80B395EC(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;
    Vec3f sp18;

    CopyF32(&sp18.x, &self->actor.world.pos.x);
    sp18.y = self->actor.world.pos.y + self->actor.depthInWater;
    CopyF32(&sp18.z, &self->actor.world.pos.z);
    func_80B395C4(play, &sp18);
}

static void func_80B39638(PlayState* play, Vec3f* arg1) {
    static s16 D_80B3A938 = 0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    Vec3f sp98;
    Vec3f sp8C;
    Vec3f sp80;
    f32 temp_f2;
    s32 i;

    D_80B3A938 += (s16)(Rand_Next() >> 0x11);

    for (i = 0; i < 2; i++) {
        D_80B3A938 += 0x8000;
        temp_f20 = Rand_ZeroOne();
        temp_f22 = Math_SinS(D_80B3A938) * temp_f20;
        temp_f24 = Rand_ZeroOne();
        temp_f2 = Math_CosS(D_80B3A938) * temp_f20;

        sp98.x = arg1->x + (temp_f22 * 5.0f);
        sp98.y = arg1->y + (temp_f24 * 25.0f);
        sp98.z = arg1->z + (temp_f2 * 5.0f);

        sp8C.x = temp_f22 * 1.55f;
        sp8C.y = temp_f24 * -0.7f;
        sp8C.z = temp_f2 * 1.55f;

        sp80.x = sp8C.x * -0.02f;
        sp80.y = sp8C.y * -0.025f;
        sp80.z = sp8C.z * -0.02f;

        EffectSsIceSmoke_Spawn(play, &sp98, &sp8C, &sp80, (s32)(Rand_ZeroOne() * 30.0f) + 68);
    }
}

static void func_80B39834(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;
    s32 i;

    for (i = 0; i < 3; i++) {
        EffectSsBubble_Spawn(play, &self->actor.world.pos, 0.0f, 20.0f, 30.0f, (Rand_ZeroOne() * 0.11f) + 0.03f);
    }
}

static void func_80B39908(ObjSnowball2* self, PlayState* play) {
    Vec3f spAC;
    Vec3f spA0;
    Vec3f sp94;
    s32 i;

    if (self->collider.elements[0].base.acElemFlags & ACELEM_HIT) {
        Vec3s* hitPos = &self->collider.elements[0].base.acDmgInfo.hitPos;

        for (i = 0; i < 4; i++) {
            sp94.x = ((Rand_ZeroOne() * 14.0f) - 7.0f) + hitPos->x;
            sp94.y = ((Rand_ZeroOne() * 14.0f) - 7.0f) + hitPos->y;
            sp94.z = ((Rand_ZeroOne() * 14.0f) - 7.0f) + hitPos->z;

            spA0.x = (Rand_ZeroOne() - 0.5f) * 1.6f;
            spA0.y = -0.8f;
            spA0.z = (Rand_ZeroOne() - 0.5f) * 1.6f;

            spAC.x = spA0.x * -0.06f;
            spAC.y = spA0.y * -0.06f;
            spAC.z = spA0.z * -0.06f;

            FUN_004d7334(play, &sp94, &spA0, &spAC, &D_80B3A914, &D_80B3A918, (s32)(Rand_ZeroOne() * 40.0f) + 10,
                         (s32)(Rand_ZeroOne() * 30.0f) + 10);
        }
    }
}

static void func_80B39B28(ObjSnowball2* self, PlayState* play) {
    if ((self->unk_1AE == 0) && (play->roomNum != self->unk_1AF)) {
        self->unk_1AE = 1;
    }
}

static void func_80B39B5C(ObjSnowball2* self, PlayState* play) {
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_SMALL_SNOWBALL_BROKEN);
}

static InitChainEntry sInitChain[] = {
    ICHAIN_F32_DIV1000(gravity, -2000, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(terminalVelocity, -20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 2000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 25, ICHAIN_STOP),
};

static void func_80B39C78(ObjSnowball2* self) {
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_1AD = 0;
    self->actionFunc = func_80B39C9C;
}

#ifdef NON_MATCHING
// 10 words off, same length: the stores after func_80B38E20 (the mass, unk_1AF, the flags, unk_1AD, the action and the
// byte at actor+0x20) come in another order.
void ObjSnowball2_Init(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    self->model = func_003B9C2C(&self->actor, play, 13, 1);
    Collider_InitJntSph(play, &self->collider);
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->actor.shape.rot.y = Rand_Next() >> 0x10;
    ActorShape_Init(&self->actor.shape, 200.0f, NULL, 12.5f);
    self->actor.shape.shadowAlpha = 130;
    Collider_SetJntSph(play, &self->collider, &self->actor, &sJntSphInit, self->colliderElements);
    func_80B38E20(self);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->unk_1AF = self->actor.room;
    func_80B39C78(self);
    self->actor.unk_020[0] |= 8;
}
#endif

void FUN_00488bf0(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    func_0048E654(&self->model);
}

static void func_80B39F60(ObjSnowball2* self) {
    self->actor.world.pos.y += (600.0f - self->actor.shape.yOffset) * self->actor.scale.y;
    self->unk_1AC = 6;
    self->actor.shape.yOffset = 600.0f;
    self->actionFunc = func_80B39FA8;
}

static void func_80B3A498(ObjSnowball2* self) {
    CopyF32(&self->actor.home.pos.x, &self->actor.world.pos.x);
    self->unk_1AC = 69;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actor.home.pos.y = self->actor.world.pos.y + self->actor.depthInWater;
    CopyF32(&self->actor.home.pos.z, &self->actor.world.pos.z);
    self->actor.world.pos.y += self->actor.shape.yOffset * self->actor.scale.y;
    self->actor.shape.yOffset = 0.0f;
    self->actor.speed = 0.0f;
    self->actionFunc = func_80B3A500;
}

#ifdef NON_MATCHING
void func_80B39C9C(ObjSnowball2* self, PlayState* play) {
    s32 pad;
    s32 sp38 = (self->collider.base.acFlags & AC_HIT) != 0;
    s32 pad2;

    if (sp38) {
        self->collider.base.acFlags &= ~AC_HIT;
    }

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.room = -1;
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        if (FUN_00493a18(ENOBJSNOWBALL2_GET_3F(&self->actor))) {
            func_80B38E88(self, play);
        }
        func_80B38EFC(self, play);
        Player_PlaySfx(GET_PLAYER(play), NA_SE_PL_PULL_UP_SNOWBALL);
        func_80B39F60(self);
    } else if ((self->actor.bgCheckFlags & BGCHECKFLAG_WATER) &&
               ((self->actor.shape.yOffset * self->actor.scale.y) < self->actor.depthInWater)) {
        func_80B3A498(self);
    } else if (sp38 && (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 0x0583FFBC)) {
        func_80B38E88(self, play);
        func_80B39108(self, play);
        func_80B39B5C(self, play);
        Actor_Kill(&self->actor);
        return;
    } else {
        if (sp38 && (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 2)) {
            func_80B39908(self, play);
        }

        if (self->unk_1AD == 0) {
            Actor_MoveWithGravity(&self->actor);
            Actor_UpdateBgCheckInfo(play, &self->actor, 15.0f, 15.0f, 0.0f,
                                    UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
            if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
                (DynaPoly_GetActor(&play->colCtx, self->actor.floorBgId) == NULL)) {
                self->unk_1AD = 1;
                self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            }
        }

        if (self->actor.xzDistToPlayer < 800.0f) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
            if (self->actor.xzDistToPlayer < 150.0f) {
                FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
                if (self->actor.xzDistToPlayer < 100.0f) {
                    if (ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, GET_PLAYER(play)->actor.world.rot.y)) >=
                        0x5556) {
                        Actor_OfferGetItem(&self->actor, play, GI_NONE, 36.0f, 30.0f);
                    }
                }
            }
        }
    }
}

// The game picks r0 where armcc picks r1 in the inlined func_80B39B28 and for the room store.
static void func_80B3A0D8(ObjSnowball2* self) {
    self->unk_1AC = 90;
    self->actor.colChkInfo.mass = 180;
    self->unk_1A8 = FUN_00376320(-5000, 4000);
    self->unk_1AA = FUN_00376320(-800, 1600);
    self->actionFunc = func_80B3A13C;
}

void func_80B39FA8(ObjSnowball2* self, PlayState* play) {
    s32 pad;
    Vec3f sp30;
    s32 bgId;

    func_80B39B28(self, play);

    if (self->unk_1AC > 0) {
        self->unk_1AC--;
        func_80B38EFC(self, play);
    }

    if (Actor_HasNoParent(&self->actor, play)) {
        self->actor.room = play->roomNum;
        self->actor.speed *= 2.4351313f;
        self->actor.velocity.y *= 0.5428835f;
        self->actor.gravity = -2.8f;
        Actor_MoveWithGravity(&self->actor);
        Actor_UpdateBgCheckInfo(play, &self->actor, 15.0f, 15.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
        func_80B3A0D8(self);
    } else {
        CopyF32(&sp30.x, &self->actor.world.pos.x);
        sp30.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&sp30.z, &self->actor.world.pos.z);
        self->actor.floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &sp30);
    }
}

void func_80B3A13C(ObjSnowball2* self, PlayState* play) {
    s32 pad;
    s32 sp38 = (self->collider.base.atFlags & AT_HIT) != 0;
    s32 sp34 = (self->collider.base.ocFlags1 & OC1_HIT) != 0;
    s32 sp30;

    if (sp38) {
        self->collider.base.atFlags &= ~AT_HIT;
    }

    if (sp34) {
        self->collider.base.ocFlags1 &= ~OC1_HIT;
    }

    if (self->unk_1AC > 0) {
        self->unk_1AC--;
    }

    func_80B39B28(self, play);

    if ((((self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_WALL)) || sp38) &&
         !(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) ||
        (self->unk_1AC <= 0)) {
        func_80B38E88(self, play);
        func_80B39108(self, play);
        func_80B39B5C(self, play);
        Actor_Kill(&self->actor);
        return;
    }

    sp30 = false;
    if (self->actor.bgCheckFlags & (BGCHECKFLAG_WATER | BGCHECKFLAG_WATER_TOUCH)) {
        if ((self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) || (self->actor.speed > 3.0f)) {
            if (self->actor.depthInWater < (1200.0f * self->actor.scale.y)) {
                func_80B39470(&self->actor, play);
                func_80B395EC(&self->actor, play);
            }
            if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_BOMB_DROP_WATER);
            }
        } else if ((((play->gameplayFrames % 16) == 0) || ((Rand_Next() >> 0x10) == 0)) &&
                   (self->actor.depthInWater < (1200.0f * self->actor.scale.y))) {
            func_80B395EC(&self->actor, play);
        }

        func_80B39834(&self->actor, play);
        self->unk_1A8 >>= 1;
        self->unk_1AA >>= 1;

        if (sp34) {
            self->actor.speed *= 0.8617738f;
        } else {
            self->actor.speed *= 0.7503702f;
        }
        self->actor.velocity.y *= 0.417743f;
        self->actor.gravity *= 0.417743f;
        if (self->actor.speed < 0.4f) {
            sp30 = true;
        }
    } else {
        if (sp34) {
            self->actor.speed *= 0.8617738f;
        } else {
            self->actor.speed *= 0.9731523f;
        }
        self->actor.velocity.y *= 0.9731523f;
    }

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 15.0f, 15.0f, 0.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
    self->actor.shape.rot.x += STEP_30FPS(self->unk_1A8);
    self->actor.shape.rot.y += STEP_30FPS(self->unk_1AA);
    func_80B38E20(self);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    if (sp30) {
        func_80B3A498(self);
    } else {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
    }
}

void func_80B3A500(ObjSnowball2* self, PlayState* play) {
    Actor* thisx = &self->actor;
    f32 phi_f0;
    f32 temp_f14 = thisx->home.pos.y - thisx->world.pos.y;
    f32 temp_f12 = thisx->scale.y * 600.0f;

    self->unk_1AC--;

    thisx->speed *= 0.78837353f;

    self->unk_1A8 >>= 1;
    self->unk_1AA >>= 1;

    thisx->shape.rot.x += STEP_30FPS(self->unk_1A8);
    thisx->shape.rot.y += STEP_30FPS(self->unk_1AA);

    if (temp_f14 < -temp_f12) {
        thisx->gravity = thisx->scale.y * -40.0f;
        phi_f0 = 0.94f;
    } else if (temp_f12 < temp_f14) {
        thisx->gravity = thisx->scale.y * 24.0f;
        phi_f0 = 0.8f;
    } else if (temp_f12 > 0.001f) {
        thisx->gravity = (((1.6f * temp_f14) / temp_f12) + -1.0f + 0.6f) * 0.5f * 40.0f * thisx->scale.y;
        phi_f0 = (((-0.13999999f * temp_f14) / temp_f12) + 0.94f + 0.8f) * 0.5f;
    } else {
        thisx->gravity = 0.0f;
        phi_f0 = 1.0f;
    }

    thisx->velocity.y *= FUN_00618758(SQ(phi_f0));
    thisx->velocity.y += thisx->gravity * (2.0f / 3.0f);
    thisx->world.pos.y += thisx->velocity.y * (2.0f / 3.0f);

    if (((play->gameplayFrames % 16) == 0) || ((Rand_Next() >> 0x10) == 0)) {
        func_80B395C4(play, &thisx->home.pos);
    }

    if (self->unk_1AC <= 0) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->unk_1AC < 30) {
        thisx->scale.x -= 0.00125f * (2.0f / 3.0f);
        thisx->scale.y = thisx->scale.x;
        CopyF32(&thisx->scale.z, &thisx->scale.x);

        if ((self->unk_1AC >= 9) && (temp_f14 < temp_f12)) {
            func_80B39638(play, &thisx->home.pos);
        }

        if (self->unk_1AC == 15) {
            func_80B38E88(self, play);
        }

        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_MELT_LEVEL);
    } else {
        func_80B38E20(self);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

void ObjSnowball2_Update(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;

    self->actionFunc(self, play);

    if (self->actor.projectedPos.z < 460.0f) {
        if (self->actor.projectedPos.z > 200.0f) {
            self->actor.shape.shadowAlpha = (460 - (s32)self->actor.projectedPos.z) >> 1;
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        } else if (self->actor.projectedPos.z > -10.0f) {
            self->actor.shape.shadowAlpha = 130;
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        } else {
            self->actor.shape.shadowDraw = NULL;
        }
    } else {
        self->actor.shape.shadowDraw = NULL;
    }
}

// 0x4BF234, mm's ObjSnowball2_Draw by the draw slot of the actor's profile (0x68BEB8): draws the model with a
// copy of the actor's matrix.
void FUN_004bf234(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
