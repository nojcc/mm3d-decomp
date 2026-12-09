/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Hakugin_Bombwall/z_bg_hakugin_bombwall.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's own constants
 * and calls:
 * - D_80ABCFC0's collision header and display list are indices (0 and 1 for the first wall, -1 and -1 for the
 *   second); Init loads the mesh from FUN_00334434 and makes the wall's model with FUN_001f4fec, Destroy frees it
 *   with FUN_004d196c and Draw draws it at the actor's modelMtx (FUN_001fe898, FUN_0020a898);
 * - the debris timers are 1.5 times mm's (unk_2C 9 and 27, mm's 6 and 18), func_80ABCD98 sets unk_1AC to 30 (mm's
 *   20) and func_80ABCB5C plays the sound for 90 frames (mm's 60);
 * - func_80ABBFC0 and func_80ABC58C rotate the actor's own modelMtx with FUN_00226120 and FUN_00224540 (MM3D's
 *   Matrix_RotateY and Matrix_MultVec3f on a matrix of the caller's) where mm uses the matrix stack;
 * - D_80ABD034 is built on first use (a Vec3fCtor; mm's is constant data); D_80ABCFB4 is in .bss, initialised at
 *   run time, so it is declared extern;
 * - CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1); DynaPoly_DisableCollision is
 *   FUN_004d66a0 and DynaPolyActor_IsPlayerOnTop is FUN_004ec7dc; EffectSsKakera_Spawn takes a display-list index
 *   (2, mm's object_hakugin_obj_DL_009830).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Hakugin_Bombwall/z_bg_hakugin_bombwall.h"

extern "C" {

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x00000008, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 80, 80, 0, { 0, 0, 0 } },
};

Color_RGBA8 D_80ABCFAC = { 210, 210, 210, 255 };
Color_RGBA8 D_80ABCFB0 = { 140, 140, 140, 255 };

// mm's { 0.0f, 0.33f, 0.0f }; MM3D's is in .bss, initialised at run time.
extern Vec3f D_80ABCFB4;

typedef struct {
    /* 0x00 */ s32 unk_00; // mm's collision header; MM3D's index for FUN_00334434
    /* 0x04 */ s32 unk_04; // mm's display list; MM3D's model index for FUN_001f4fec
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ BgHakuginBombwallUnkFunc unk_20;
    /* 0x24 */ BgHakuginBombwallUnkFunc2 unk_24;
    /* 0x28 */ BgHakuginBombwallUnkFunc2 unk_28;
    /* 0x2C */ s32 unk_2C;
} BgHakuginBombwallStruct; // size = 0x30

BgHakuginBombwallStruct D_80ABCFC0[] = {
    {
        0,
        1,
        70.0f,
        600.0f,
        400.0f,
        80,
        80,
        0x8,
        4225.0f,
        func_80ABCB5C,
        func_80ABBFC0,
        func_80ABC58C,
        9,
    },
    {
        -1,
        -1,
        10.0f,
        600.0f,
        300.0f,
        50,
        20,
        0x408,
        4225.0f,
        func_80ABCC00,
        func_80ABC2E0,
        func_80ABC7FC,
        27,
    },
};

s32 D_80ABD020[] = { -73, -40, -8, 24, 57 };

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 4000, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// NON_MATCHING: 30 words off; register allocation, and armcc schedules the add of the matrix pointer one slot
// earlier.
void func_80ABBFC0(BgHakuginBombwall* self, PlayState* play) {
    f32 temp;
    Vec3f spF0;
    Vec3f spE4;
    Vec3f spD8;
    Vec3f spCC;
    s32 pad;
    s16 phi_s1;
    s16 phi_s0;
    s32 i;
    s32 j;

    FUN_00226120(&self->dyna.actor.modelMtx, MTXMODE_NEW, BINANG_TO_RAD(self->dyna.actor.shape.rot.y));

    for (i = 0; i < 6; i++) {
        temp = (i + 1) * (80.0f / 3.0f);
        for (j = 0; j < ARRAY_COUNT(D_80ABD020); j++) {
            spD8.x = D_80ABD020[j] + (s32)(Rand_Next() >> 0x1C);
            spD8.y = ((Rand_ZeroOne() - 0.5f) * 15.0f) + temp;
            spD8.z = (Rand_ZeroOne() * 20.0f) - 10.0f;

            spCC.x = ((Rand_ZeroOne() - 0.5f) * 7.0f) + (spD8.x * (7.0f / 90.0f));
            spCC.y = (Rand_ZeroOne() * 7.0f) - 2.0f;
            spCC.z = spD8.z * 0.3f;

            FUN_00224540(&spF0, &self->dyna.actor.modelMtx, &spD8);
            FUN_00224540(&spE4, &self->dyna.actor.modelMtx, &spCC);

            spF0.x += self->dyna.actor.world.pos.x;
            spF0.y += self->dyna.actor.world.pos.y;
            spF0.z += self->dyna.actor.world.pos.z;

            if ((Rand_Next() % 4) == 0) {
                phi_s0 = 32;
            } else {
                phi_s0 = 64;
            }

            if ((s32)Rand_Next() > 0) {
                phi_s0 |= 1;
                phi_s1 = 1;
                FUN_004d7334(play, &spF0, &gZeroVec3f, &D_80ABCFB4, &D_80ABCFAC, &D_80ABCFB0,
                             (Rand_Next() >> 0x1B) + 70, (Rand_Next() >> 0x1A) + 60);
            } else {
                phi_s1 = 0;
            }

            EffectSsKakera_Spawn(play, &spF0, &spE4, &spF0, -550, phi_s0, 30, 0, 0, (s32)(Rand_ZeroOne() * 22.0f) + 5,
                                 phi_s1, 0, 50, -1, OBJECT_HAKUGIN_OBJ, 2);
        }
    }
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 28 words off; self and the angle swap r5 and r6, and the game addresses D_80ABD034 from
// D_80ABCFB4 (both in this file's .bss), which this file declares extern.
void func_80ABC2E0(BgHakuginBombwall* self, PlayState* play) {
    static Vec3fCtor D_80ABD034(0.0f, 3.0f, 0.0f);
    s32 pad;
    s32 i;
    s16 phi_s2;
    s16 phi_v0;
    s16 phi_v1;
    s16 phi_t0;
    s16 temp_s1;
    Vec3f spC8;
    Vec3f spBC;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;

    for (i = 0, phi_s2 = 0; i < 25; i++, phi_s2 += 0x4E20) {
        temp_f20 = (25 - i) * 2.4f;
        temp_f22 = Math_SinS(phi_s2) * temp_f20;
        temp_f24 = Math_CosS(phi_s2) * temp_f20;

        spC8.x = self->dyna.actor.world.pos.x + temp_f22;
        CopyF32(&spC8.y, &self->dyna.actor.world.pos.y);
        spC8.z = self->dyna.actor.world.pos.z + temp_f24;

        spBC.x = ((Rand_ZeroOne() - 0.5f) * 10.0f) + (temp_f22 * 0.13333334f);
        spBC.y = (Rand_ZeroOne() * 17.0f) + 7.0f;
        spBC.z = ((Rand_ZeroOne() - 0.5f) * 10.0f) + (temp_f24 * 0.13333334f);

        temp_s1 = (Rand_Next() % 4) + (i >> 2) + 4;

        if ((Rand_Next() % 4) == 0) {
            phi_v0 = 32;
        } else {
            phi_v0 = 64;
        }

        if (temp_s1 >= 8) {
            phi_v0 |= 1;
            phi_v1 = 1;
            phi_t0 = -550;
        } else {
            phi_v1 = 0;
            phi_t0 = -400;
        }

        EffectSsKakera_Spawn(play, &spC8, &spBC, &spC8, phi_t0, phi_v0, 30, 0, 0, temp_s1, phi_v1, 0, 50, -1,
                             OBJECT_HAKUGIN_OBJ, 2);

        if ((i & 1) == 0) {
            FUN_004d7334(play, &spC8, &D_80ABD034, &D_80ABCFB4, &D_80ABCFAC, &D_80ABCFB0, (Rand_Next() >> 0x1B) + 60,
                         (Rand_Next() >> 0x1A) + 50);
        }
    }
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 28 words off; register allocation and VFP register numbering.
void func_80ABC58C(BgHakuginBombwall* self, PlayState* play) {
    s32 pad;
    Vec3f spD8;
    Vec3f spCC;
    Vec3f spC0;
    Vec3f spB4;
    Vec3f spA8;
    Vec3f sp9C;
    s32 i;
    s16 phi_s1;
    f32 temp_f20;
    f32 temp_f22;

    spA8.y = 0.0f;
    spB4.y = 0.3f;

    FUN_00226120(&self->dyna.actor.modelMtx, MTXMODE_NEW, BINANG_TO_RAD(self->dyna.actor.shape.rot.y));

    for (i = 0, phi_s1 = 0; i < 21; i++, phi_s1 += 0x618) {
        temp_f20 = Math_SinS(phi_s1);
        temp_f22 = Math_CosS(phi_s1);

        sp9C.x = (i - 10) * 9.0f;
        sp9C.y = (Rand_ZeroOne() * 40.0f) + 15.0f;
        sp9C.z = temp_f20 * 10.0f;

        spA8.x = ((Rand_ZeroOne() - 0.5f) * 7.0f) + (temp_f22 * -12.0f);
        spA8.z = ((Rand_ZeroOne() - 0.5f) * 7.0f) + (temp_f20 * 16.0f);

        spB4.x = spA8.x * -0.09f;
        spB4.z = spA8.z * -0.09f;

        FUN_00224540(&spC0, &self->dyna.actor.modelMtx, &sp9C);
        FUN_00224540(&spCC, &self->dyna.actor.modelMtx, &spA8);
        FUN_00224540(&spD8, &self->dyna.actor.modelMtx, &spB4);

        spC0.x += self->dyna.actor.world.pos.x;
        spC0.y += self->dyna.actor.world.pos.y;
        spC0.z += self->dyna.actor.world.pos.z;

        FUN_004d7334(play, &spC0, &spCC, &spD8, &D_80ABCFAC, &D_80ABCFB0, (Rand_Next() >> 0x1A) + 60,
                     (Rand_Next() >> 0x1B) + 60);
    }
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 40 words off; the game's frame has a further 12-byte slot and numbers its VFP registers
// otherwise.
void func_80ABC7FC(BgHakuginBombwall* self, PlayState* play) {
    s32 pad;
    Vec3f spB8;
    Vec3f spAC;
    Vec3f spA0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    s16 phi_s0;
    s32 i;

    spAC.y = 0.0f;
    spB8.y = 0.3f;

    for (i = 0, phi_s0 = 0; i < 20; i++, phi_s0 += 0xCCC) {
        temp_f20 = Math_SinS(phi_s0);
        temp_f22 = Math_CosS(phi_s0);
        temp_f24 = Rand_ZeroOne() * 60.0f;

        spA0.x = (temp_f22 * temp_f24) + self->dyna.actor.world.pos.x;
        spA0.y = (Rand_ZeroOne() * 20.0f) + self->dyna.actor.world.pos.y;
        spA0.z = (temp_f20 * temp_f24) + self->dyna.actor.world.pos.z;

        spAC.x = ((Rand_ZeroOne() - 0.5f) * 7.0f) + (temp_f20 * 15.0f);
        spAC.z = ((Rand_ZeroOne() - 0.5f) * 7.0f) + (temp_f22 * 15.0f);

        spB8.x = spAC.x * -0.095f;
        spB8.z = spAC.z * -0.095f;

        FUN_004d7334(play, &spA0, &spAC, &spB8, &D_80ABCFAC, &D_80ABCFB0, (Rand_Next() >> 0x1A) + 60,
                     (Rand_Next() >> 0x1B) + 60);
    }
}
#endif

void BgHakuginBombwall_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    BgHakuginBombwall* self = (BgHakuginBombwall*)thisx;
    BgHakuginBombwallStruct* ptr = &D_80ABCFC0[BGHAKUGIN_BOMBWALL_100(&self->dyna.actor)];

    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    Collider_InitCylinder(play, &self->collider);

    if (Flags_GetSwitch(play, BGHAKUGIN_BOMBWALL_SWITCH_FLAG(&self->dyna.actor))) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, ptr->unk_00));
    FUN_001f4fec(&self->dyna.actor, play, &self->model, ptr->unk_04, 0);

    Collider_SetCylinder(play, &self->collider, &self->dyna.actor, &sCylinderInit);
    self->collider.dim.radius = ptr->unk_14;
    self->collider.dim.height = ptr->unk_16;
    self->collider.elem.acDmgInfo.dmgFlags = ptr->unk_18;
    Collider_UpdateCylinder(thisx, &self->collider);

    Actor_SetFocus(&self->dyna.actor, ptr->unk_08);
    CopyF32(&self->dyna.actor.cullingVolumeScale, &ptr->unk_0C);
    CopyF32(&self->dyna.actor.cullingVolumeDownward, &ptr->unk_10);
    self->actionFunc = func_80ABCCE4;
}

void FUN_004e8320(Actor* thisx, PlayState* play) {
    BgHakuginBombwall* self = (BgHakuginBombwall*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}

#ifdef NON_MATCHING
// NON_MATCHING: 11 words off; the game tests the distance with vcmpe and bcs and keeps the two ifs
// apart.
s32 func_80ABCB5C(BgHakuginBombwall* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        if (self->collider.base.ac != NULL) {
            Actor* thisx = &self->dyna.actor;

            if (Math3D_Vec3fDistSq(&thisx->world.pos, &self->collider.base.ac->world.pos) <
                D_80ABCFC0[BGHAKUGIN_BOMBWALL_100(thisx)].unk_1C) {
                SoundSource_PlaySfxAtFixedWorldPos(play, &thisx->world.pos, 90, NA_SE_EV_WALL_BROKEN);
                return true;
            }
        }
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 11 words off; register allocation around the nested tests.
s32 func_80ABCC00(BgHakuginBombwall* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 8) {
            if (self->collider.base.ac != NULL) {
                Actor* thisx = &self->dyna.actor;

                if (Math3D_Vec3fDistSq(&thisx->world.pos, &self->collider.base.ac->world.pos) <
                    D_80ABCFC0[BGHAKUGIN_BOMBWALL_100(thisx)].unk_1C) {
                    SoundSource_PlaySfxAtFixedWorldPos(play, &thisx->world.pos, 50, NA_SE_EV_WALL_BROKEN);
                    return true;
                }
            }
        } else if (FUN_004ec7dc(&self->dyna)) {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->dyna.actor.world.pos, 50, NA_SE_EV_WALL_BROKEN);
            return true;
        }
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 4 words off; scheduling of the table entry's address.
void func_80ABCCE4(BgHakuginBombwall* self, PlayState* play) {
    BgHakuginBombwallStruct* ptr = &D_80ABCFC0[BGHAKUGIN_BOMBWALL_100(&self->dyna.actor)];

    if (ptr->unk_20(self, play)) {
        self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        self->actionFunc = func_80ABCD98;
    } else {
        self->collider.base.acFlags &= ~AC_HIT;
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 4 words off; scheduling of the table entry's address.
void func_80ABCD98(BgHakuginBombwall* self, PlayState* play) {
    s32 pad;

    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        BgHakuginBombwallStruct* ptr = &D_80ABCFC0[BGHAKUGIN_BOMBWALL_100(&self->dyna.actor)];

        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        ptr->unk_24(self, play);
        self->dyna.actor.draw = NULL;
        self->unk_1AC = 30;
        Flags_SetSwitch(play, BGHAKUGIN_BOMBWALL_SWITCH_FLAG(&self->dyna.actor));
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
        self->actionFunc = func_80ABCE60;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 12 words off; register allocation (the table entry and self).
void func_80ABCE60(BgHakuginBombwall* self, PlayState* play) {
    BgHakuginBombwallStruct* ptr = &D_80ABCFC0[BGHAKUGIN_BOMBWALL_100(&self->dyna.actor)];

    self->unk_1AC--;
    if (self->unk_1AC <= 0) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        Actor_Kill(&self->dyna.actor);
    } else if (self->unk_1AC == ptr->unk_2C) {
        ptr->unk_28(self, play);
    }
}
#endif

// BgHakuginBombwall_Update; the game has five byte-identical copies, so it keeps its address name.
void FUN_004f85dc(Actor* thisx, PlayState* play) {
    BgHakuginBombwall* self = (BgHakuginBombwall*)thisx;

    self->actionFunc(self, play);
}

void FUN_004f85b4(Actor* thisx, PlayState* play) {
    BgHakuginBombwall* self = (BgHakuginBombwall*)thisx;

    FUN_001fe898(self->model, &thisx->modelMtx);
    FUN_0020a898(self->model, 0);
}
}
