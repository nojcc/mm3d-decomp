/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_HsStump/z_obj_hsstump.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * ObjHsStump_Init makes the actor's model (func_003B9C2C), loads the collision header from the actor's object by
 * index (FUN_00334434) where mm names object_hsstump_Colheader_0011B0, sets bit 3 of the actor's byte at +0x20, and
 * disables the collision through FUN_004d66a0 (mm's DynaPoly_DisableCollision); ObjHsStump_Appear enables it
 * through FUN_004e9810 (mm's DynaPoly_EnableCollision). FUN_004385c4 frees the model (func_0048E654).
 * ObjHsStump_SetupAppear plays sound 0x1000431 through Audio_PlaySfx where mm plays NA_SE_EN_NPC_APPEAR.
 * ObjHsStump_Appear (not matching yet, NON_MATCHING): the shake angle is DEG_TO_BINANG((framesAppeared + 1) * 40) where
 * mm adds 0x2000 to rotAngle each frame, and multiplies rotFactor by the sine where mm multiplies the sine by
 * rotFactor; the tree grows from frame 15 (mm's 10, times 1.5 for 30 frames a second); sIceSmokeAccel is built on first
 * use (a function-local static behind C++'s guard) where mm has file-scope constant data, and the smoke spawns only
 * when framesAppeared is 0 (mm also tests framesAppeared <= 10 around that). ObjHsStump_SetupAppear is static (MM3D
 * inlines it); FUN_003098c8 is called out of line from ObjHsStump_Appear. ObjHsStump_Draw draws the model
 * (MM3D's) and is not ported.
 */
#include "game/actors/Obj_HsStump/z_obj_hsstump.h"

extern "C" {

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 180, ICHAIN_STOP),
};

void ObjHsStump_Init(Actor* thisx, PlayState* play) {
    ObjHsStump* self = (ObjHsStump*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    self->isHidden = OBJHSSTUMP_GET_ISHIDDEN(thisx);
    self->switchFlag = OBJHSSTUMP_GET_SWITCH_FLAG(thisx);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    self->model = func_003B9C2C(&self->dyna.actor, play, 0, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    self->dyna.actor.unk_020[0] |= 8;
    switch (self->isHidden) {
        case true:
            if (Flags_GetSwitch(play, self->switchFlag)) {
                self->isHidden = false;
            } else {
                self->dyna.actor.draw = NULL;
                Actor_SetScale(&self->dyna.actor, 0.0f);
                FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
            }
            FALLTHROUGH;
        case false:
            FUN_003098c8(self, play);
            break;

        default:
            break;
    }
}

void FUN_003098c8(ObjHsStump* self, PlayState* play) {
    self->actionFunc = ObjHsStump_Idle;
}

static void ObjHsStump_SetupAppear(ObjHsStump* self, PlayState* play) {
    self->dyna.actor.draw = ObjHsStump_Draw;
    self->framesAppeared = 0;
    self->rotAngle = 0;
    self->rotFactor = 3640.0f;
    Audio_PlaySfx(0x1000431);
    self->actionFunc = ObjHsStump_Appear;
}

void ObjHsStump_Idle(ObjHsStump* self, PlayState* play) {
    if ((self->isHidden == true) && Flags_GetSwitch(play, self->switchFlag)) {
        ObjHsStump_SetupAppear(self, play);
    }
}

#ifdef NON_MATCHING
// 15 words off: register allocation: the game keeps 0.0f in s16 and the 16384.0f step in s17, armcc the reverse,
// and then stores iceSmokePosOffset.z and iceSmokeVelOffset.x with one vstm.
void ObjHsStump_Appear(ObjHsStump* self, PlayState* play) {
    if (self->framesAppeared >= 0) {
        s16 rotAngle;

        Math_SmoothStepToF(&self->rotFactor, 0.0f, 1.0f, self->framesAppeared + 18.0f, 0.01f);
        rotAngle = DEG_TO_BINANG((self->framesAppeared + 1) * 40);
        self->dyna.actor.shape.rot.x = (self->rotFactor * Math_SinS(rotAngle)) + self->dyna.actor.home.rot.x;
        self->dyna.actor.shape.rot.z = (self->rotFactor * Math_SinS(rotAngle * 2)) + self->dyna.actor.home.rot.z;
    }
    if (self->framesAppeared == 0) {
        static Vec3fCtor sIceSmokeAccel(0.0f, 0.0f, 0.0f);
        s32 i;
        s16 numDirections = 4;
        Vec3f iceSmokePosOffset;
        Vec3f iceSmokeVelOffset;
        s16 iceSmokeAngle;
        Vec3f iceSmokeVel;
        f32 baseAngle;
        Vec3f iceSmokePos;

        iceSmokePosOffset.x = 1.0f;
        iceSmokePosOffset.y = 0.5f;
        iceSmokePosOffset.z = 0.0f;

        iceSmokeVelOffset.x = 1.0f;
        iceSmokeVelOffset.y = 0.5f;
        iceSmokeVelOffset.z = 0.0f;

        baseAngle = (s32)DEG_TO_BINANG_ALT3(360.0f / numDirections);

        for (i = 0; i < numDirections; i++) {
            iceSmokeAngle = i * baseAngle;
            Lib_Vec3f_TranslateAndRotateY(&self->dyna.actor.world.pos, iceSmokeAngle, &iceSmokePosOffset, &iceSmokePos);
            Lib_Vec3f_TranslateAndRotateY(&gZeroVec3f, iceSmokeAngle, &iceSmokeVelOffset, &iceSmokeVel);
            EffectSsIceSmoke_Spawn(play, &iceSmokePos, &iceSmokeVel, &sIceSmokeAccel, 100);
        }
    }
    if (self->framesAppeared >= 15) {
        Math_SmoothStepToF(&self->dyna.actor.scale.x, 18.0f * 0.01f, 1.0f, 0.01f, 0.001f);
        Actor_SetScale(&self->dyna.actor, self->dyna.actor.scale.x);
    }
    if (self->dyna.actor.scale.x == (18.0f * 0.01f)) {
        self->isHidden = false;
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        FUN_003098c8(self, play);
    }
    self->framesAppeared++;
}
#endif

void FUN_004385c4(Actor* thisx, PlayState* play) {
    ObjHsStump* self = (ObjHsStump*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}

void FUN_00487ea4(Actor* thisx, PlayState* play) {
    ObjHsStump* self = (ObjHsStump*)thisx;

    self->actionFunc(self, play);
}

// 0x487E64: draws the model with a copy of the actor's matrix, where mm draws display lists.
void ObjHsStump_Draw(Actor* thisx, PlayState* play) {
    ObjHsStump* self = (ObjHsStump*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
