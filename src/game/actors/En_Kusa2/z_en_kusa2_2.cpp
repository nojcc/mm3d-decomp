/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kusa2/z_en_kusa2.c.
 * EnKusa2_Init, with func_80A5BA58, func_80A5CAD4, func_80A5D5E0 and func_80A5D7A4 inlined. */
#include "game/actors/En_Kusa2/z_en_kusa2.h"

// mm's, together at 0x67C404
s16 D_80A60B08 = 0;
s16 D_80A60B0A = 0;
s16 D_80A60B0C = 0;
s16 D_80A60B0E = 0;
s16 D_80A60B10 = 0;
u32 D_80A60900 = 0;

extern "C" {

#ifdef NON_MATCHING
// MM3D's: D_80A5EAEC and D_80A5EAF0 are in the play state, and the models are loaded here. About 76 words off.
static s32 func_80A5BA58(EnKusa2* self, PlayState* play) {
    Vec3f sp24;
    s32 bgId;

    CopyF32(&sp24.x, &self->actor.world.pos.x);
    sp24.y = self->actor.world.pos.y + 30.0f;
    CopyF32(&sp24.z, &self->actor.world.pos.z);
    self->actor.floorHeight =
        BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &sp24);
    if (self->actor.floorHeight > BGCHECK_Y_MIN) {
        self->actor.floorBgId = bgId;
        CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        Math_Vec3f_Copy(&self->actor.home.pos, &self->actor.world.pos);
        return true;
    }
    return false;
}

static void func_80A5CAD4(u32* arg0) {
    memset(arg0, 0, sizeof(D_80A5F1C0));
}

static void func_80A5D5E0(EnKusa2* self) {
    self->actionFunc = FUN_004afcdc;
}

static void func_80A5D7A4(EnKusa2* self) {
    self->actor.draw = FUN_0050963c;
    self->actionFunc = func_80A5D7C4;
}

void EnKusa2_Init(Actor* thisx, PlayState* play) {
    EnKusa2* self = (EnKusa2*)thisx;
    s32 i;

    Actor_ProcessInitChain(thisx, sEnKusa2InitChain);

    self->model = NULL;
    for (i = 0; i < ARRAY_COUNT(self->models); i++) {
        self->models[i] = NULL;
    }
    self->unk_2C0 = play;

    if (!ENKUSA2_GET_1(&self->actor)) {
        self->actor.update = FUN_004da130;
        self->actor.draw = NULL;
        self->actor.flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;
        Actor_ChangeCategory(play, &play->actorCtx, thisx, ACTORCAT_BG);
        self->unk_27E = 0;
        if (play->D_80A5EAEC) {
            play->D_80A5EAEC = false;
            D_80A60900 = play->gameplayFrames;
            func_80A5CAD4(D_80A5F1C0);
            D_80A60B08 = Rand_Next() >> 0x10;
            D_80A60B0A = Rand_Next() >> 0x10;
            D_80A60B0C = Rand_Next() >> 0x10;
            D_80A60B0E = Rand_Next() >> 0x10;
            D_80A60B10 = Rand_Next() >> 0x10;
            FUN_00334790();
        }
        FUN_0050d254(thisx, play, ARRAY_COUNT(self->models), self->models, 11, 1);
        func_80A5D5E0(self);
    } else {
        Collider_InitCylinder(play, &self->collider);
        if (!func_80A5BA58(self, play)) {
            Actor_Kill(thisx);
            return;
        }

        FUN_001f4fec(thisx, play, &self->model, 10, 0);
        FUN_001b654c((ModelMaterial*)self->actor.unk_17C, 0);
        Collider_SetCylinder(play, &self->collider, thisx, &sEnKusa2CylinderInit);
        Collider_UpdateCylinder(thisx, &self->collider);
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
        self->unk_28E[0] = play->D_80A5EAF0 & 7;
        play->D_80A5EAF0++;
        self->actor.shape.shadowAlpha = 0;
        self->unk_28F = 255;
        self->actor.shape.shadowScale = 1.0f;
        func_80A5D7A4(self);
    }
}
#endif
}
