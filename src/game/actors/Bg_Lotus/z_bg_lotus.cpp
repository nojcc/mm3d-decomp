/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Lotus/z_bg_lotus.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: the mesh
 * is FUN_00334434(actor, play, 0) where mm's is &gLilyPadCol; after loading it MM3D stores the model
 * func_003B9C2C(actor, play, 0, 1) makes and sets bit 3 of actor.unk_020[0]; and unk168 is 0x90 (mm's 0x60,
 * scaled for 30 fps).
 * func_80AD68DC: unk168 runs from 0x90 (mm's 0x60) at M_PIf / 72 a frame (mm's / 48) and unk166 is set to 60 (mm's
 * 40), all scaled for 30 frames a second; the offsets are sp34 * Math_SinS(...) (mm's Math_SinS(...) * sp34), the
 * order the game multiplies in. func_80AD6830, inlined in it and in func_80AD6A88 and static here, steps its angle
 * by M_PIf / 6 (mm's / 4) and divides by 120.0f * 0.1f (mm's 80.0f * 0.1f).
 * func_80AD6A88 sinks 2.0f / 3.0f a frame (mm's 1.0f) after a reversed clamp (unk160 < y, mm's y > unk160); its
 * Math_StepToF steps scale.x to 5.0f * 0.001f (mm's 0.0f) and MM3D then sets scale.x to 0.0f; unk166 is 150 (mm's
 * 100).
 * func_80AD6B68 resets unk168 to 0x90 and copies home.pos x and z to world.pos before it sets unk168 and the action
 * (mm copies them last).
 * DynaPolyActor_IsPlayerOnTop, DynaPoly_DisableCollision and DynaPoly_EnableCollision are FUN_004ec7dc, FUN_004d66a0
 * and FUN_004e9810.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Bg_Lotus/z_bg_lotus.h"

extern "C" {

void BgLotus_Init(Actor* thisx, PlayState* play) {
    BgLotus* self = (BgLotus*)thisx;
    s32 pad;
    s32 bgId;

    Actor_ProcessInitChain(&self->dyna.actor, sBgLotusInitChain);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    self->model = func_003B9C2C(&self->dyna.actor, play, 0, 1);
    self->dyna.actor.unk_020[0] |= 8;
    self->dyna.actor.floorHeight = BgCheck_EntityRaycastFloor5(&play->colCtx, &self->dyna.actor.floorPoly, &bgId,
                                                               &self->dyna.actor, &self->dyna.actor.world.pos);
    self->unk168 = 0x90;
    self->dyna.actor.world.rot.y = (s32)Rand_Next() >> 0x10;
    self->actionFunc = func_80AD68DC;
}

static void func_80AD6830(BgLotus* self) {
    f32 temp_fv1;

    if (self->dyna.actor.params == 0) {
        temp_fv1 = Math_SinF(self->unk166 * (M_PIf / 6)) * ((0.014f * (self->unk166 / (120.0f * 0.1f))) + 0.01f);
        self->dyna.actor.scale.x = (1.0f + temp_fv1) * 0.1f;
        self->dyna.actor.scale.z = (1.0f - temp_fv1) * 0.1f;
    }
}

void func_80AD68DC(BgLotus* self, PlayState* play) {
    f32 sp34;

    self->unk168--;
    sp34 = Math_SinF(self->unk168 * (M_PIf / 72)) * 6.0f;

    if (self->dyna.actor.params == 0) {
        self->dyna.actor.world.pos.x = (sp34 * Math_SinS(self->dyna.actor.world.rot.y)) + self->dyna.actor.home.pos.x;
        self->dyna.actor.world.pos.z = (sp34 * Math_CosS(self->dyna.actor.world.rot.y)) + self->dyna.actor.home.pos.z;
        if (self->unk168 == 0) {
            self->unk168 = 0x90;
            self->dyna.actor.world.rot.y += (s16)((s32)Rand_Next() >> 0x12);
        }
    }
    if (self->unk160 < self->dyna.actor.floorHeight) {
        self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight;
    } else {
        self->dyna.actor.world.pos.y = self->unk160;
        if (FUN_004ec7dc(&self->dyna)) {
            if (!self->unk164) {
                EffectSsGRipple_Spawn(play, &self->dyna.actor.world.pos, 0x3E8, 0x578, 0);
                EffectSsGRipple_Spawn(play, &self->dyna.actor.world.pos, 0x3E8, 0x578, 8);
                self->unk166 = 60;
            }
            if (GET_PLAYER_FORM != PLAYER_FORM_DEKU) {
                self->unk166 = 60;
                self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                self->actionFunc = func_80AD6A88;
                return;
            }
            self->unk164 = true;
        } else {
            self->unk164 = false;
        }
    }
    if (self->unk166 > 0) {
        self->unk166--;
    }
    func_80AD6830(self);
}

void func_80AD6A88(BgLotus* self, PlayState* play) {
    if (self->unk160 < self->dyna.actor.world.pos.y) {
        self->dyna.actor.world.pos.y = self->unk160;
    }
    self->dyna.actor.world.pos.y -= 2.0f / 3.0f;
    if (self->dyna.actor.world.pos.y <= self->dyna.actor.floorHeight) {
        self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight;
        self->unk166 = 0;
    }
    if (self->unk166 > 0) {
        self->unk166--;
        func_80AD6830(self);
    } else {
        if (Math_StepToF(&self->dyna.actor.scale.x, 5.0f * 0.001f, 5.0f * 0.001f)) {
            self->dyna.actor.draw = NULL;
            self->unk166 = 150;
            FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
            self->actionFunc = func_80AD6B68;
            self->dyna.actor.scale.x = 0.0f;
        }
        CopyF32(&self->dyna.actor.scale.z, &self->dyna.actor.scale.x);
    }
}

void func_80AD6B68(BgLotus* self, PlayState* play) {
    if (self->unk166 > 0) {
        self->unk166--;
    } else if ((self->dyna.actor.xzDistToPlayer > 100.0f) && (self->dyna.actor.projectedPos.z < 0.0f)) {
        self->dyna.actor.draw = BgLotus_Draw;
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        Actor_SetScale(&self->dyna.actor, 0.1f);
        if (self->unk160 < self->dyna.actor.floorHeight) {
            self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight;
        } else {
            self->dyna.actor.world.pos.y = self->unk160;
        }
        self->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        CopyF32(&self->dyna.actor.world.pos.x, &self->dyna.actor.home.pos.x);
        CopyF32(&self->dyna.actor.world.pos.z, &self->dyna.actor.home.pos.z);
        self->unk168 = 0x90;
        self->actionFunc = func_80AD68DC;
    }
}

void BgLotus_Update(Actor* thisx, PlayState* play) {
    BgLotus* self = (BgLotus*)thisx;
    s32 pad;
    WaterBox* waterBox;

    BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.z,
                                  &self->unk160, &waterBox);
    self->actionFunc(self, play);
}

// 0x3F0FE4: draws the model with a copy of the actor's matrix, where mm draws display lists.
void BgLotus_Draw(Actor* thisx, PlayState* play) {
    BgLotus* self = (BgLotus*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
