/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Hakugin_Elvpole/z_bg_hakugin_elvpole.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: Init makes the
 * actor model (func_003B9C2C) after setting the scale, the collision header comes from the actor's object through
 * FUN_00334434, and unk_15E starts at 150 (mm's 100, 30 frames a second). */
#include "game/actors/Bg_Hakugin_Elvpole/z_bg_hakugin_elvpole.h"

extern "C" {

#ifdef NON_MATCHING
// 13 words off: the game keeps play in r5 and zeroes colHeader before saving it, ours keeps play in r6.
void BgHakuginElvpole_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    CollisionHeader* colHeader = NULL;
    BgHakuginElvpole* self = (BgHakuginElvpole*)thisx;

    Actor_SetScale(&self->dyna.actor, 0.1f);
    self->model = func_003B9C2C(&self->dyna.actor, play, 3, 1);
    self->actionFunc = func_80ABD92C;
    DynaPolyActor_Init(&self->dyna, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 1), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    self->unk_15C = 0;
    self->unk_160 = false;
    if ((BGHAKUGINELVPOLE_GET_SWITCH_FLAG(&self->dyna.actor) != 0x7F) &&
        Flags_GetSwitch(play, BGHAKUGINELVPOLE_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->unk_15E = 150;
    } else {
        self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y - 320.0f;
        self->unk_15E = -1;
    }
}
#endif

// 0x4EFF74, mm's BgHakuginElvpole_Draw by the draw slot of the actor's profile (0x65D034): draws the model with a
// copy of the actor's matrix.
void FUN_004eff74(Actor* thisx, PlayState* play) {
    BgHakuginElvpole* self = (BgHakuginElvpole*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
