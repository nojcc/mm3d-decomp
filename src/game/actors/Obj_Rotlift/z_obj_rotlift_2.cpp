/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Rotlift/z_obj_rotlift.c.
 * ObjRotlift_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Obj_Rotlift/z_obj_rotlift.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: a model beside the collision mesh, whose table holds two indices (0x68BC48) and is read first (0x438B1C); no
// animated material. About 49 words off: the registers of play and of the model's data
// (0x438B04).
static ObjRotliftModelInfo sModelInfo[] = {
    { 0, 0 },
    { 1, 1 },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 4000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 800, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 800, ICHAIN_STOP),
};

void ObjRotlift_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    ObjRotlift* self = (ObjRotlift*)thisx;
    s32 type = OBJROTLIFT_GET_TYPE(&self->dyna.actor);
    s32 dekuFlowerParams;
    s32 i;
    ObjRotliftModelInfo* modelInfo = &sModelInfo[type];
    DynaPolyActor** dekuFlowers;

    Actor_ProcessInitChain(thisx, sInitChain);
    if (type == OBJROTLIFT_TYPE_PLATFORMS) {
        for (dekuFlowers = self->dekuFlowers, i = 0; i < ARRAY_COUNT(self->dekuFlowers); i++, dekuFlowers++) {
            if (!OBJROTLIFT_FIRST_DEKU_FLOWER_IS_GOLD(thisx) || (i != 0)) {
                dekuFlowerParams = DEKU_FLOWER_PARAMS(DEKU_FLOWER_TYPE_PINK);
            } else {
                dekuFlowerParams = DEKU_FLOWER_PARAMS(DEKU_FLOWER_TYPE_GOLD);
            }

            *dekuFlowers = (DynaPolyActor*)Actor_SpawnAsChild(
                &play->actorCtx, thisx, play, ACTOR_OBJ_ETCETERA, self->dyna.actor.world.pos.x,
                self->dyna.actor.world.pos.y, self->dyna.actor.world.pos.z, self->dyna.actor.shape.rot.x,
                self->dyna.actor.shape.rot.y, self->dyna.actor.shape.rot.z, dekuFlowerParams);
        }

        ObjRotlift_MoveDekuFlowers(self);
    }

    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS | DYNA_TRANSFORM_ROT_Y);

    DynaPolyActor_LoadMesh(play, &self->dyna,
                           (struct CollisionHeader*)FUN_00334434(thisx, play, modelInfo->colHeaderIndex));
    self->model = func_003B9C2C(thisx, play, modelInfo->modelIndex, 1);
}
#endif
}
