/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bigicicle/z_obj_bigicicle.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's icicle shakes for 75 frames where mm's shakes for 50, so
 * func_80AE9180 scales the shake by 2/3. ObjBigicicle_Init: MM3D's cylinder dims are f32 products cast back to s16
 * (`dim.x = (s16)(dim.x * sp30)` for mm's `dim.x *= sp30`); mm's Lib_SegmentedToVirtual block for D_80AE9878 and
 * D_80AE9890 is gone, and after actionFunc MM3D fills models[0..3] with func_003B9C2C(thisx, play, 1..4, 1) and sets
 * bit 3 of the actor's byte at +0x20 (as ObjSnowball2_Init does). sInitChain, sCylinderInit1 and sCylinderInit2 are
 * placed at their addresses (symbols/data.csv). FUN_004be0d0 (mm's ObjBigicicle_Draw) draws MM3D's models where mm
 * draws display lists: it sets up the material at +0x17C (0x4BE0E8) and draws models[unk_149] (0x4BE110) and
 * models[3] (0x4BE140); mm's AnimatedMat_Draw(play, D_80AE9878) has no call here. */
#include "game/actors/Obj_Bigicicle/z_obj_bigicicle.h"
#include "game/actors/Obj_Ice_Poly/z_obj_ice_poly.h"

extern "C" {

extern Vec3f D_80AE987C; // mm's { 0.0f, -1.0f, 0.0f }, in MM3D's .bss

Color_RGBA8 D_80AE9894 = { 250, 250, 250, 255 };
Color_RGBA8 D_80AE9898 = { 180, 180, 180, 255 };

void func_80AE9258(ObjBigicicle* self, PlayState* play) {
    Actor* itemAction;
    f32 temp_f0;
    ObjIcePoly* icePoly;

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);

    itemAction = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;

    while (itemAction != NULL) {
        if (itemAction->id == ACTOR_OBJ_ICE_POLY) {
            icePoly = (ObjIcePoly*)itemAction;
            temp_f0 = self->actor.world.pos.y - icePoly->actor.world.pos.y;
            if ((temp_f0 < icePoly->colliders1[0].dim.height) && (temp_f0 > 0.0f) &&
                (Actor_WorldDistXZToActor(&self->actor, &icePoly->actor) < icePoly->colliders1[0].dim.radius)) {
                Flags_SetSwitch(play, OBJBIGICLE_GET_SWITCH_FLAG(&self->actor));
                self->actionFunc = func_80AE939C;
                return;
            }
        }
        itemAction = itemAction->next;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actionFunc = func_80AE939C;
    } else {
        Collider_UpdateCylinder(&self->actor, &self->collider1);
        Collider_UpdateCylinder(&self->actor, &self->collider2);
    }
}

#ifdef NON_MATCHING
// 9 words off: MM3D copies world.pos.x and .z for the sound's position through core registers (ldr/str), where this
// goes through s0 (vldr/vstr); a struct copy is 32 off. MM3D's chunks carry no display list (0 for mm's
// object_bigicicle_DL_0009B0) and its sound is NA_SE_EV_ICE_PIECE.
void func_80AE8DE4(ObjBigicicle* self, PlayState* play) {
    s32 i;
    Vec3f sp98;
    Vec3f sp8C;
    f32 temp_f20 = self->actor.scale.x * (50.0f / 3.0f);

    for (i = 0; i < 10; i++) {
        sp98.x = (Rand_CenteredFloat(4.0f) * temp_f20) + self->actor.world.pos.x;
        sp98.y = ((Rand_ZeroFloat(20.0f) - 35.0f) * temp_f20) + self->actor.world.pos.y;
        sp98.z = (Rand_CenteredFloat(4.0f) * temp_f20) + self->actor.world.pos.z;

        sp8C.x = Rand_CenteredFloat(13.0f);
        sp8C.y = Rand_ZeroFloat(2.0f);
        sp8C.z = Rand_CenteredFloat(13.0f);

        EffectSsHahen_Spawn(play, &sp98, &sp8C, &D_80AE987C, HAHEN_XLU, (Rand_ZeroFloat(20.0f) + 30.0f) * temp_f20,
                            OBJECT_BIGICICLE, 40, 0);
    }

    sp98.x = self->actor.world.pos.x;
    sp98.y = self->actor.world.pos.y - (25.0f * temp_f20);
    sp98.z = self->actor.world.pos.z;

    SoundSource_PlaySfxAtFixedWorldPos(play, &sp98, 40, NA_SE_EV_ICE_PIECE);
}
#endif

void func_80AE8FD4(ObjBigicicle* self, PlayState* play) {
    if ((self->collider1.base.acFlags & AC_HIT) ||
        ((self->collider2.base.acFlags & AC_HIT) && (self->collider2.elem.acHitElem->atDmgInfo.dmgFlags & 0x3820))) {
        if ((self->unk_148 == 0) || (self->unk_149 == 1)) {
            CutsceneManager_Queue(self->actor.csId, 1);
            self->actionFunc = func_80AE9090;
            return;
        }

        func_80AE8DE4(self, play);
        self->unk_149++;
        self->unk_14A = 75;
        self->actionFunc = func_80AE9180;
    }
}

void func_80AE9180(ObjBigicicle* self, PlayState* play) {
    self->unk_14A--;

    if (self->unk_14A > 0) {
        self->unk_14A--;
        self->actor.shape.rot.x =
            BINANG_ADD((s32)(Rand_CenteredFloat(0x580) * (0.02f * (2.0f / 3)) * self->unk_14A), 0x4000);
        self->actor.shape.rot.z = Rand_CenteredFloat(0x580) * (0.02f * (2.0f / 3)) * self->unk_14A;
    } else {
        self->actor.shape.rot.x = 0x4000;
        self->actor.shape.rot.z = 0;
        CutsceneManager_Stop(self->actor.csId);
        self->actionFunc = func_80AE8FD4;
    }
}

void func_80AE939C(ObjBigicicle* self, PlayState* play) {
    s32 i;
    Vec3f sp98;
    Vec3f sp8C;
    f32 temp_f20 = self->actor.scale.x * (50.0f / 3.0f);

    for (i = 0; i < 20; i++) {
        sp8C.x = Rand_CenteredFloat(15.0f);
        sp8C.y = Rand_ZeroFloat(7.0f) + 3.0f;
        sp8C.z = Rand_CenteredFloat(15.0f);

        sp98.x = self->actor.world.pos.x + (sp8C.x * 5.0f * temp_f20);
        sp98.y = self->actor.world.pos.y + (sp8C.y * 7.0f * temp_f20);
        sp98.z = self->actor.world.pos.z + (sp8C.z * 5.0f * temp_f20);

        EffectSsHahen_Spawn(play, &sp98, &sp8C, &D_80AE987C, HAHEN_XLU, (Rand_ZeroFloat(30.0f) + 40.0f) * temp_f20,
                            OBJECT_BIGICICLE, 30, 0);
    }

    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_GLASSBROKEN_IMPACT);
    CutsceneManager_Stop(self->actor.csId);
    Actor_Kill(&self->actor);
}

#ifdef NON_MATCHING
// 2 words off: MM3D moves play into r0 for the first CollisionCheck_SetAC before it copies &play->colChkCtx to r6.
void ObjBigicicle_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjBigicicle* self = (ObjBigicicle*)thisx;
    Vec3f sp44;

    self->actionFunc(self, play);

    if (Rand_ZeroOne() < 0.05f) {
        sp44.x = (((215.0f + Rand_ZeroFloat(65.0f)) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1)) * self->actor.scale.x) +
                 self->actor.world.pos.x;
        sp44.y = ((((Rand_ZeroFloat(1400.0f) + -150.0f) - 2100.0f) + self->actor.shape.yOffset) * self->actor.scale.y) +
                 self->actor.world.pos.y;
        sp44.z = (((215.0f + Rand_ZeroFloat(65.0f)) * ((Rand_ZeroOne() < 0.5f) ? -1 : 1)) * self->actor.scale.z) +
                 self->actor.world.pos.z;

        EffectSsKirakira_SpawnDispersed(play, &sp44, &gZeroVec3f, &gZeroVec3f, &D_80AE9894, &D_80AE9898, 2000, 5);
    }

    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider1.base);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider2.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider1.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider2.base);
}
#endif

static ColliderCylinderInit sCylinderInit1 = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x00003820, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 23, 68, -40, { 0, 0, 0 } },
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
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 31, 90, -150, { 0, 0, 0 } },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(gravity, -2, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 5600, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// 2 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void ObjBigicicle_Init(Actor* thisx, PlayState* play) {
    ObjBigicicle* self = (ObjBigicicle*)thisx;
    f32 sp30;
    s32 sp28;

    Actor_ProcessInitChain(thisx, sInitChain);

    sp28 = OBJBIGICLE_GET_FF00(thisx);
    if ((sp28 == 0) || (sp28 == 0xFF)) {
        sp28 = 0x3C;
    }
    Actor_SetScale(thisx, sp28 * 0.001f);

    self->actor.params = OBJBIGICLE_GET_SWITCH_FLAG_MASK(thisx);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    sp30 = sp28 * (1.0f / 60.0f);

    Collider_InitAndSetCylinder(play, &self->collider1, thisx, &sCylinderInit1);
    self->collider1.dim.radius = (s16)(self->collider1.dim.radius * sp30);
    self->collider1.dim.height = (s16)(self->collider1.dim.height * sp30);
    self->collider1.dim.yShift = (s16)(self->collider1.dim.yShift * sp30);

    Collider_InitAndSetCylinder(play, &self->collider2, thisx, &sCylinderInit2);
    self->collider2.dim.radius = (s16)(self->collider2.dim.radius * sp30);
    self->collider2.dim.height = (s16)(self->collider2.dim.height * sp30);
    self->collider2.dim.yShift = (s16)(self->collider2.dim.yShift * sp30);

    if (Flags_GetSwitch(play, OBJBIGICLE_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(thisx);
        return;
    }

    self->unk_148 = self->actor.shape.rot.x;
    self->actor.shape.rot.x = 0x4000;

    Collider_UpdateCylinder(thisx, &self->collider1);
    Collider_UpdateCylinder(thisx, &self->collider2);

    self->unk_149 = 0;
    self->actionFunc = func_80AE8FD4;

    self->models[0] = func_003B9C2C(thisx, play, 1, 1);
    self->models[1] = func_003B9C2C(thisx, play, 2, 1);
    self->models[2] = func_003B9C2C(thisx, play, 3, 1);
    self->models[3] = func_003B9C2C(thisx, play, 4, 1);
    self->actor.unk_020[0] |= 8;
}
#endif

// 0x4BE0D0, mm's ObjBigicicle_Draw by the draw slot of the actor's profile (0x689FC4).
void FUN_004be0d0(Actor* thisx, PlayState* play) {
    ObjBigicicle* self = (ObjBigicicle*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, false);
    FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
    FUN_001b654c((ModelMaterial*)self->actor.unk_17C, 0);
    if (self->models[self->unk_149] != NULL) {
        FUN_001fe898(self->models[self->unk_149], &mtx);
        FUN_0020a898(self->models[self->unk_149], 0);
    }
    if (self->models[3] != NULL) {
        FUN_001fe898(self->models[3], &mtx);
        FUN_0020a898(self->models[3], 0);
    }
}
}
