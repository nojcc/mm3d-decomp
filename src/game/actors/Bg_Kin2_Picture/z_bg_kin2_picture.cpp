/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Kin2_Picture/z_bg_kin2_picture.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * BgKin2Picture_IsSkulltulaCollected and BgKin2Picture_SetupWait are static (MM3D inlines them); the mesh is the
 * object's collision header 1 (FUN_0060a6f8 on FUN_0048e800); DynaPoly_DisableCollision is FUN_004d66a0; the
 * vertices go through a matrix of the function's own (FUN_001f0738 and FUN_00224540, mm's
 * Matrix_SetTranslateRotateYXZ and Matrix_MultVec3f); the flag's u8 cast comes before its shift
 * (BG_KIN2_PICTURE_GET_3FC); and BgKin2Picture_Init makes MM3D's model (func_003B9C2C, model 2) at the end. */
#include "game/actors/Bg_Kin2_Picture/z_bg_kin2_picture.h"

extern "C" {

#ifdef NON_MATCHING
// BgKin2Picture_Init, with BgKin2Picture_IsSkulltulaCollected and BgKin2Picture_SetupWait inlined: 46 words off. The
// game's frame is 16 bytes larger (vertices at sp+16, the matrix at sp+56), it loads world.pos for FUN_001f0738 with
// one vldmia, and takes the flag as lsl 24 and lsr 26 with no sign test (armcc: lsr 2, ands 63, bmi).
static bool BgKin2Picture_IsSkulltulaCollected(PlayState* play, s32 skulltulaParams) {
    s32 flag = -1;

    if ((u8)skulltulaParams & 3) {
        flag = BG_KIN2_PICTURE_GET_3FC(skulltulaParams);
    }

    return (flag >= 0) && Flags_GetTreasure(play, flag);
}

static void BgKin2Picture_SetupWait(BgKin2Picture* self) {
    self->actionFunc = BgKin2Picture_Wait;
}

void BgKin2Picture_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    BgKin2Picture* self = (BgKin2Picture*)thisx;
    s32 skulltulaParams;
    Vec3f vertices[3];
    s32 i;
    s32 j;
    ColliderTrisElementInit* element;
    MtxF mtx;

    Actor_ProcessInitChain(&self->dyna.actor, sBgKin2PictureInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    DynaPolyActor_LoadMesh(play, &self->dyna, FUN_0060a6f8(FUN_0048e800(&self->dyna.actor, play), 1));
    FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_InitTris(play, &self->colliderTris);
    Collider_SetTris(play, &self->colliderTris, &self->dyna.actor, &sBgKin2PictureTrisInit, self->colliderElement);
    FUN_001f0738(&mtx, self->dyna.actor.world.pos, &self->dyna.actor.shape.rot);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < ARRAY_COUNT(vertices); j++) {
            element = &sBgKin2PictureTrisInit.elements[i];
            FUN_00224540(&vertices[j], &mtx, &element->dim.vtx[j]);
        }
        Collider_SetTrisVertices(&self->colliderTris, i, &vertices[0], &vertices[1], &vertices[2]);
    }

    Actor_SetFocus(&self->dyna.actor, 23.0f);
    skulltulaParams = BG_KIN2_PICTURE_SKULLTULA_SPAWN_PARAM(&self->dyna.actor);

    if (BG_KIN2_PICTURE_SKULLTULA_COLLECTED(&self->dyna.actor) ||
        BgKin2Picture_IsSkulltulaCollected(play, skulltulaParams)) {
        self->skulltulaNoiseTimer = -1;
    }

    BgKin2Picture_SetupWait(self);
    self->model = func_003B9C2C(&self->dyna.actor, play, 2, 1);
}
#endif
}
