/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse_Game_Check/z_en_horse_game_check.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's func_808F96E4: the
 * collision header is the object's first (FUN_00334434), and with no matrix stack it rotates the floor matrix with
 * FUN_00226120 and scales it in place where mm uses Matrix_Put, Matrix_RotateYS, Matrix_Scale and Matrix_Get.
 * func_808F987C loads its collision through FUN_00334434(actor, play, 0) and makes the model with
 * FUN_001f4fec(actor, play, &model, -1, NULL).
 */
#include "game/actors/En_Horse_Game_Check/z_en_horse_game_check.h"

extern "C" {

#ifdef NON_MATCHING
// 17 words off: the game loads the return value 1 into r7 before DynaPolyActor_Init and keeps it, and stores
// floorPoly before unk_15C.
static void Matrix_Scale(MtxF* mtx, f32 x, f32 y, f32 z) {
    mtx->mf[0][0] *= x;
    mtx->mf[1][0] *= x;
    mtx->mf[2][0] *= x;
    mtx->mf[0][1] *= y;
    mtx->mf[1][1] *= y;
    mtx->mf[2][1] *= y;
    mtx->mf[0][2] *= z;
    mtx->mf[1][2] *= z;
    mtx->mf[2][2] *= z;
}

s32 func_808F96E4(EnHorseGameCheck* self, PlayState* play) {
    CollisionHeader* sp78 = NULL;
    MtxF sp38;

    self->dyna.actor.scale.x = self->dyna.actor.scale.y = self->dyna.actor.scale.z = self->unk_160 * 0.01f;
    DynaPolyActor_Init(&self->dyna, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 1), &sp78);

    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, sp78);
    self->unk_15C = ENHORSEGAMECHECK_FF_7;
    self->dyna.actor.floorPoly = NULL;
    self->dyna.actor.world.pos.y += 100.0f;

    self->dyna.actor.floorHeight =
        BgCheck_EntityRaycastFloor2(play, &play->colCtx, &self->dyna.actor.floorPoly, &self->dyna.actor.world.pos);
    self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight + 1.0f;
    func_800C0094(self->dyna.actor.floorPoly, self->dyna.actor.world.pos.x, self->dyna.actor.floorHeight,
                  self->dyna.actor.world.pos.z, &sp38);

    FUN_00226120(&sp38, MTXMODE_APPLY, BINANG_TO_RAD(self->dyna.actor.shape.rot.y));
    Matrix_Scale(&sp38, self->dyna.actor.scale.x, self->dyna.actor.scale.y, self->dyna.actor.scale.y);

    FUN_002272ec(&sp38, &self->dyna.actor.shape.rot, true);
    self->dyna.actor.world.rot = self->dyna.actor.shape.rot;
    return true;
}
#endif

#ifdef NON_MATCHING
// 14 words off: the game loads the return value 1 into r7 before Actor_ProcessInitChain and keeps it there.
s32 func_808F987C(EnHorseGameCheck* self, PlayState* play) {
    CollisionHeader* colHeader = NULL;

    Actor_ProcessInitChain(&self->dyna.actor, sEnHorseGameCheckInitChain);
    self->dyna.actor.scale.z = 1.0f;
    self->dyna.actor.scale.y = 1.0f;
    self->dyna.actor.scale.x = 1.0f;
    DynaPolyActor_Init(&self->dyna, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 0), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    self->unk_15C = ENHORSEGAMECHECK_FF_8;
    FUN_001f4fec(&self->dyna.actor, play, &self->model, -1, NULL);
    return true;
}
#endif
}
