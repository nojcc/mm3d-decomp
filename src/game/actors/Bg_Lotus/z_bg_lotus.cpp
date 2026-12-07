/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Lotus/z_bg_lotus.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: the mesh
 * is FUN_00334434(actor, play, 0) where mm's is &gLilyPadCol; after loading it MM3D stores the model
 * func_003B9C2C(actor, play, 0, 1) makes and sets bit 3 of actor.unk_020[0]; and unk168 is 0x90 (mm's 0x60,
 * scaled for 30 fps). */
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
}
