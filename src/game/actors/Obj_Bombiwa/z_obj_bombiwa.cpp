/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bombiwa/z_obj_bombiwa.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: ObjBombiwa_Init makes the boulder's models with
 * func_003B9C2C after Collider_InitCylinder (model for the small boulder, largeModels and fragmentModels for the large
 * one); EffectSsKakera_Spawn takes a display-list index, 4 and 6 for mm's object_bombiwa_DL_005990 and
 * object_bombiwa_DL_0009E0; func_80939EF4 hits for 8 frames where mm's hit for 5, and the large boulder's pieces fall
 * for 120 frames, mm's 80. sColChkInfoInit is declared before D_8093A998 (the game's data has it first); the file's
 * statics are placed at their addresses (symbols/data.csv). func_80939EF4 is context: it keeps D_8093A9D0 in the
 * file's data.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_00487518 is mm's ObjBombiwa_Update, unchanged. */
#include "game/actors/Obj_Bombiwa/z_obj_bombiwa.h"

extern "C" {

static ColliderCylinderInit sCylinderInit1 = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x81C37FBE, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 55, 70, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sCylinderInit2 = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x81C37BBE, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 75, 130, 0, { 0, 0, 0 } },
};

typedef struct {
    /* 0x0 */ ColliderCylinderInit* collider;
    /* 0x4 */ ActorShadowFunc unk_04;
    /* 0x8 */ ActorFunc unk_08;
    /* 0xC */ s32 (*unk_0C)(Actor*);
} ObjBombiwaStruct2; // size = 0x10

static CollisionCheckInfoInit sColChkInfoInit = { 0, 12, 60, MASS_IMMOVABLE };

static ObjBombiwaStruct2 D_8093A998[] = {
    { &sCylinderInit1, ActorShadow_DrawCircle, func_8093A418, func_809393B0 },
    { &sCylinderInit2, NULL, func_8093A608, func_80939470 },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 2000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 400, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 500, ICHAIN_STOP),
};

static s16 D_8093A9D0[] = {
    17, 14, 10, 8, 7, 5, 3, 2,
};

static s16 D_8093A9E0[] = {
    16, 12, 8, 6, 5, 4, 3, 2,
};

s32 func_809393B0(Actor* thisx) {
    ObjBombiwa* self = (ObjBombiwa*)thisx;

    if (self->collider.base.acFlags & AC_HIT) {
        Actor* ac = self->collider.base.ac;

        if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 0x80000000) {
            if ((ac != NULL) && (Math3D_Vec3fDistSq(&self->actor.world.pos, &ac->world.pos) < SQ(150.0f))) {
                return true;
            }
        } else if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 8) {
            if ((ac != NULL) && (Math3D_Vec3fDistSq(&self->actor.world.pos, &ac->world.pos) < SQ(95.0f))) {
                return true;
            }
        } else if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 0x500) {
            return true;
        }
    }
    return false;
}

s32 func_80939470(Actor* thisx) {
    ObjBombiwa* self = (ObjBombiwa*)thisx;

    if (self->collider.base.acFlags & AC_HIT) {
        Actor* temp_v0 = self->collider.base.ac;

        if (temp_v0 != NULL) {
            if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 0x80000000) {
                if (Math3D_Vec3fDistSq(&self->actor.world.pos, &temp_v0->world.pos) < SQ(175.0f)) {
                    return true;
                }
            } else if ((self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 8) &&
                       (Math3D_Vec3fDistSq(&self->actor.world.pos, &temp_v0->world.pos) < SQ(115.0f))) {
                return true;
            }
        }
    }
    return false;
}

#ifdef NON_MATCHING
// ObjBombiwa_Init is 33 words off and func_8093A1F0 79: the game copies self into a second register for the inlined
// func_80939594 (Init) and spills self and play to second stack slots for the inlined func_80939C50 (func_8093A1F0),
// which moves their registers and stack frame (24 bytes larger in the game).
static s32 ObjBombiwa_IsUnderwater(ObjBombiwa* self, PlayState* play) {
    s32 pad;
    WaterBox* waterBox;
    f32 waterSurface;
    s32 bgId;

    if (BgCheck_GetWaterSurface(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z, &waterSurface,
                                &waterBox, &bgId) &&
        (self->actor.world.pos.y < waterSurface)) {
        return true;
    }
    return false;
}

static void func_80939594(ObjBombiwa* self, PlayState* play) {
    s32 pad;
    Vec3f sp28;
    s32 bgId;

    CopyF32(&sp28.x, &self->actor.world.pos.x);
    sp28.y = self->actor.world.pos.y + 30.0f;
    CopyF32(&sp28.z, &self->actor.world.pos.z);

    self->actor.floorHeight =
        BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &sp28);
}

static void func_80939EE0(ObjBombiwa* self) {
    self->actionFunc = func_80939EF4;
}

// 12 words off, all in the inlined func_80939594: the height sum's two halves, sp28's address and its copies are in
// other registers.
void ObjBombiwa_Init(Actor* thisx, PlayState* play) {
    ObjBombiwa* self = (ObjBombiwa*)thisx;
    s32 sp34 = OBJBOMBIWA_GET_100(thisx);
    ObjBombiwaStruct2* ptr = &D_8093A998[sp34];
    s32 i;

    Actor_ProcessInitChain(thisx, sInitChain);
    Collider_InitCylinder(play, &self->collider);

    if (sp34 != OBJBOMBIWA_100_0) {
        self->largeModels[0] = func_003B9C2C(thisx, play, 2, 1);
        self->largeModels[1] = func_003B9C2C(thisx, play, 0, 1);
        for (i = 0; i < ARRAY_COUNT(self->fragmentModels); i++) {
            self->fragmentModels[i] = func_003B9C2C(thisx, play, 4, 1);
        }
    } else {
        self->model = func_003B9C2C(thisx, play, 6, 1);
    }

    if (Flags_GetSwitch(play, OBJBOMBIWA_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(thisx);
        return;
    }

    Collider_SetCylinder(play, &self->collider, thisx, ptr->collider);
    Collider_UpdateCylinder(thisx, &self->collider);
    CollisionCheck_SetInfo(&thisx->colChkInfo, NULL, &sColChkInfoInit);

    if (sp34 == OBJBOMBIWA_100_0) {
        if (thisx->shape.rot.y == 0) {
            thisx->shape.rot.y = thisx->world.rot.y = Rand_Next() >> 0x10;
        }
        func_80939594(self, play);
    }
    ActorShape_Init(&thisx->shape, -200.0f, ptr->unk_04, 9.8f);
    thisx->world.pos.y = thisx->home.pos.y + 20.0f;
    thisx->draw = ptr->unk_08;
    if (ObjBombiwa_IsUnderwater(self, play)) {
        self->unk_203 |= 1;
    }
    func_80939EE0(self);
}

static void func_80939C50(PlayState* play, Vec3f* arg1) {
    Vec3f spBC;
    Vec3f spB0;
    s32 phi_v0;
    s32 phi_s0;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_8093A9E0); i++) {
        spBC.x = (Rand_ZeroOne() - 0.5f) * 15.0f;
        spBC.y = (Rand_ZeroOne() - 0.2f) * 10.0f;
        spBC.z = (Rand_ZeroOne() - 0.5f) * 15.0f;

        spB0.x = ((Rand_ZeroOne() - 0.5f) * 3.0f) + (spBC.x * 0.85f);
        spB0.y = (Rand_ZeroOne() * 15.0f) + 8.0f;
        spB0.z = ((Rand_ZeroOne() - 0.5f) * 3.0f) + (spBC.z * 0.85f);

        spBC.x += arg1->x;
        spBC.y += arg1->y;
        spBC.z += arg1->z;

        if (i == 0) {
            phi_v0 = 33;
            phi_s0 = 60;
        } else if (i == 1) {
            phi_v0 = 65;
            phi_s0 = 60;
        } else {
            phi_s0 = 40;
            if (Rand_ZeroOne() < 0.7f) {
                phi_v0 = 64;
            } else {
                phi_v0 = 32;
            }
        }
        EffectSsKakera_Spawn(play, &spBC, &spB0, &spBC, -450, phi_v0, 15, 0, 0, D_8093A9E0[i], 1, 0, phi_s0, -1,
                             OBJECT_BOMBIWA, 4);
    }

    func_800BBFB0(play, arg1, 60.0f, 4, 80, 140, 1);
}

void func_8093A1F0(ObjBombiwa* self, PlayState* play) {
    s32 pad;
    s32 i;
    Vec3f sp9C;
    ObjBombiwaStruct* ptr;
    CollisionPoly* sp94;
    s32 bgId;
    f32 temp_f0;
    s16 phi_s1;

    for (i = 0, phi_s1 = 0; i < ARRAY_COUNT(self->unk_190); i++, phi_s1 += 0x4000) {
        ptr = &self->unk_190[i];

        if (ptr->unk_1A != 0) {
            continue;
        }

        ptr->unk_10 -= 3.0f;

        ptr->unk_04.x += Math_SinS(phi_s1) * 1.5f;
        ptr->unk_04.y += ptr->unk_10;
        ptr->unk_04.z += Math_CosS(phi_s1) * 1.5f;

        ptr->unk_14.x += 0x5DC;

        CopyF32(&sp9C.x, &ptr->unk_04.x);
        sp9C.y = ptr->unk_04.y + 30.0f;
        CopyF32(&sp9C.z, &ptr->unk_04.z);

        temp_f0 = BgCheck_EntityRaycastFloor5(&play->colCtx, &sp94, &bgId, &self->actor, &sp9C);
        if ((temp_f0 <= (BGCHECK_Y_MIN + 10.0f)) || ((ptr->unk_04.y - (200.0f * ptr->unk_00)) < temp_f0)) {
            self->unk_200++;
            ptr->unk_1A = 1;
            func_80939C50(play, &ptr->unk_04);
        }
    }

    self->unk_201--;
    if ((self->unk_200 >= 4) || (self->unk_201 <= 0)) {
        Actor_Kill(&self->actor);
    }
}

// Context: func_80939EF4 keeps D_8093A9D0 in the file's data. Not measured.
static void func_80939794(ObjBombiwa* self, PlayState* play) {
    Vec3f spB4;
    Vec3f spA8;
    s32 phi_v1;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_8093A9D0); i++) {
        spB4.x = ((Rand_ZeroOne() - 0.5f) * 10.0f) + self->actor.home.pos.x;
        spB4.y = (Rand_ZeroOne() * 5.0f) + self->actor.home.pos.y + 8.0f;
        spB4.z = ((Rand_ZeroOne() - 0.5f) * 10.0f) + self->actor.home.pos.z;

        spA8.x = (Rand_ZeroOne() - 0.5f) * 15.0f;
        spA8.y = (Rand_ZeroOne() * 16.0f) + 5.0f;
        spA8.z = (Rand_ZeroOne() - 0.5f) * 15.0f;

        if (D_8093A9D0[i] > 10) {
            phi_v1 = 0x25;
        } else {
            phi_v1 = 0x21;
        }
        EffectSsKakera_Spawn(play, &spB4, &spA8, &spB4, -400, phi_v1, 10, 2, 0, D_8093A9D0[i], 1, 0, 60, -1,
                             OBJECT_BOMBIWA, 6);
    }

    func_800BBFB0(play, &self->actor.world.pos, 60.0f, 8, 80, 140, 1);
}

static void func_80939994(PlayState* play, Vec3f* arg1) {
    Vec3f spAC;
    Vec3f spA0;
    s16 phi_v0;
    s16 life;
    s32 i;

    for (i = 0; i < 16; i++) {
        spAC.x = (Rand_ZeroOne() - 0.5f) * 80.0f;
        spAC.y = Rand_ZeroOne() * 120.0f;
        spAC.z = (Rand_ZeroOne() - 0.5f) * 80.0f;

        spA0.x = ((Rand_ZeroOne() - 0.5f) * 3.0f) + (spAC.x * 0.2f);
        spA0.y = (Rand_ZeroOne() * 16.0f) + 5.0f;
        spA0.z = ((Rand_ZeroOne() - 0.5f) * 3.0f) + (spAC.z * 0.2f);

        spAC.x += arg1->x;
        spAC.y += arg1->y;
        spAC.z += arg1->z;

        if (i >= 14) {
            phi_v0 = 33;
            life = 60;
        } else if (i >= 12) {
            phi_v0 = 65;
            life = 60;
        } else {
            life = 40;
            if (Rand_ZeroOne() < 0.7f) {
                phi_v0 = 64;
            } else {
                phi_v0 = 32;
            }
        }
        EffectSsKakera_Spawn(play, &spAC, &spA0, &spAC, -450, phi_v0, 15, 0, 0, i, 1, 0, life, -1, OBJECT_BOMBIWA, 4);
    }

    func_800BBFB0(play, arg1, 120.0f, 3, 80, 140, 1);

    spAC.x = arg1->x;
    spAC.y = arg1->y + 70.0f;
    spAC.z = arg1->z;

    func_800BBFB0(play, &spAC, 120.0f, 3, 80, 140, 1);
}

static void func_8093A080(ObjBombiwa* self) {
    ObjBombiwaStruct* ptr;
    s16 phi_s2;
    s32 i;

    for (i = 0, phi_s2 = 0; i < ARRAY_COUNT(self->unk_190); i++, phi_s2 += 0x4000) {
        ptr = &self->unk_190[i];

        ptr->unk_00 = (Rand_ZeroOne() * 0.1f) + 0.05f;

        ptr->unk_04.x = (Math_SinS(phi_s2) * 50.0f) + self->actor.world.pos.x;
        ptr->unk_04.y = ((i + 1) * 31.0f) + self->actor.world.pos.y;
        ptr->unk_04.z = (Math_CosS(phi_s2) * 50.0f) + self->actor.world.pos.z;

        ptr->unk_10 = i + 3.0f;
        ptr->unk_14.x = phi_s2;
        ptr->unk_14.y = Rand_Next() >> 0x10;
        ptr->unk_14.z = 0;
        ptr->unk_1A = 0;
    }

    self->unk_200 = 0;
    self->unk_201 = 120;
    self->actionFunc = func_8093A1F0;
}

void func_80939EF4(ObjBombiwa* self, PlayState* play) {
    s32 pad;
    s32 params = OBJBOMBIWA_GET_100(&self->actor);
    ObjBombiwaStruct2* sp28 = &D_8093A998[params];

    if (self->collider.base.acFlags & AC_HIT) {
        self->unk_202 = 8;
    }

    if (sp28->unk_0C(&self->actor)) {
        Flags_SetSwitch(play, OBJBOMBIWA_GET_SWITCH_FLAG(&self->actor));
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 80, NA_SE_EV_WALL_BROKEN);
        if (OBJBOMBIWA_GET_8000(&self->actor)) {
            Audio_PlaySfx(NA_SE_SY_CORRECT_CHIME);
        }

        if (params == OBJBOMBIWA_100_0) {
            func_80939794(self, play);
            Actor_Kill(&self->actor);
        } else {
            func_80939994(play, &self->actor.world.pos);
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            func_8093A080(self);
        }
    } else {
        self->collider.base.acFlags &= ~AC_HIT;

        if (self->actor.xzDistToPlayer < 1400.0f) {
            if (self->unk_202 > 0) {
                self->unk_202--;
                if (self->unk_202 == 0) {
                    self->collider.base.colMaterial = COL_MATERIAL_HARD;
                } else {
                    self->collider.base.colMaterial = COL_MATERIAL_NONE;
                }
            }
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
            FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
        }
    }
}
#endif

void FUN_00487518(Actor* thisx, PlayState* play) {
    ObjBombiwa* self = (ObjBombiwa*)thisx;

    self->actionFunc(self, play);
}
}
