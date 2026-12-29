/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Kin2_Picture/z_bg_kin2_picture.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * BgKin2Picture_IsSkulltulaCollected and BgKin2Picture_SetupWait are static (MM3D inlines them); the mesh is the
 * object's collision header 1 (FUN_0060a6f8 on FUN_0048e800); DynaPoly_DisableCollision is FUN_004d66a0; the
 * vertices go through a matrix of the function's own (FUN_001f0738 and FUN_00224540, mm's
 * Matrix_SetTranslateRotateYXZ and Matrix_MultVec3f); the flag is bits 2 to 7 of the parameters
 * (BG_KIN2_PICTURE_GET_3FC); and BgKin2Picture_Init makes MM3D's model (func_003B9C2C, model 2) at the end.
 * BgKin2Picture_PlayCutscene, with BgKin2Picture_SetupShiver static (MM3D inlines it): the painting timer is 20 (mm's
 * 13, 0x340CCC), and CutsceneManager_IsNext takes 0 (0x340CA8) and CutsceneManager_Queue 1 (0x340CF4). */
#include "game/actors/Bg_Kin2_Picture/z_bg_kin2_picture.h"

extern "C" {

#ifdef NON_MATCHING
// BgKin2Picture_Init, with BgKin2Picture_IsSkulltulaCollected and BgKin2Picture_SetupWait inlined: 15 words off. The
// game's frame is 8 bytes larger, it loads world.pos for FUN_001f0738 with one vldmia, and the vertex loop's addresses
// are in other registers.
static bool BgKin2Picture_IsSkulltulaCollected(PlayState* play, s32 skulltulaParams) {
    s32 flag = -1;

    if (skulltulaParams & 3) {
        flag = BG_KIN2_PICTURE_GET_3FC(skulltulaParams);
    }

    return (flag >= 0) && Flags_GetTreasure(play, flag);
}

static void BgKin2Picture_SetupWait(BgKin2Picture* self) {
    self->actionFunc = BgKin2Picture_Wait;
}

void BgKin2Picture_Init(Actor* thisx, PlayState* play) {
    BgKin2Picture* self = (BgKin2Picture*)thisx;
    s32 skulltulaParams;
    Vec3f vertices[3];
    s32 i;
    s32 j;
    ColliderTrisElementInit* element;
    MtxF mtx;

    Actor_ProcessInitChain(thisx, sBgKin2PictureInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    DynaPolyActor_LoadMesh(play, &self->dyna, FUN_0060a6f8(FUN_0048e800(thisx, play), 1));
    FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_InitTris(play, &self->colliderTris);
    Collider_SetTris(play, &self->colliderTris, thisx, &sBgKin2PictureTrisInit, self->colliderElement);
    FUN_001f0738(&mtx, thisx->world.pos, &thisx->shape.rot);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < ARRAY_COUNT(vertices); j++) {
            element = &sBgKin2PictureTrisInit.elements[i];
            FUN_00224540(&vertices[j], &mtx, &element->dim.vtx[j]);
        }
        Collider_SetTrisVertices(&self->colliderTris, i, &vertices[0], &vertices[1], &vertices[2]);
    }

    Actor_SetFocus(thisx, 23.0f);
    skulltulaParams = BG_KIN2_PICTURE_SKULLTULA_SPAWN_PARAM(thisx);

    if (BG_KIN2_PICTURE_SKULLTULA_COLLECTED(thisx) || BgKin2Picture_IsSkulltulaCollected(play, skulltulaParams)) {
        self->skulltulaNoiseTimer = -1;
    }

    BgKin2Picture_SetupWait(self);
    self->model = func_003B9C2C(thisx, play, 2, 1);
}
#endif

// 0x4D626C, mm's BgKin2Picture_Update by the update slot of the actor's profile (0x65DD78).
void FUN_004d626c(Actor* thisx, PlayState* play) {
    BgKin2Picture* self = (BgKin2Picture*)thisx;

    self->actionFunc(self, play);
}

static void BgKin2Picture_SetupShiver(BgKin2Picture* self) {
    self->paintingTimer = 20;
    self->xOffsetAngle = 0;
    self->yOffsetAngle = 0;
    self->actionFunc = FUN_0025b5d0;
}

void BgKin2Picture_PlayCutscene(BgKin2Picture* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->cutsceneStarted = true;
        BgKin2Picture_SetupShiver(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
