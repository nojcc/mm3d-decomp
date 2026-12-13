/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Tomb/z_bg_haka_tomb.c. BgHakaTomb_Init.
 * `this` is `self`. func_80BD6624 is inlined.
 * MM3D's: the model is func_003B9C2C index 1, and the mesh is FUN_00334434 index 1. */
#include "game/actors/Bg_Haka_Tomb/z_bg_haka_tomb.h"

extern "C" {

extern InitChainEntry sBgHakaTombInitChain[];
void func_80BD66AC(BgHakaTomb* self, PlayState* play);

void BgHakaTomb_Init(Actor* thisx, PlayState* play) {
    BgHakaTomb* self = (BgHakaTomb*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sBgHakaTombInitChain);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    self->model = func_003B9C2C(&self->dyna.actor, play, 1, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 1));
    SubS_FillCutscenesList(&self->dyna.actor, self->csIdList, ARRAY_COUNT(self->csIdList));
    self->actionFunc = func_80BD66AC;
}
}
