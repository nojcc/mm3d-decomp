/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Hakugin_Elvpole/z_bg_hakugin_elvpole.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: Init makes the
 * actor model (func_003B9C2C) after setting the scale, the collision header comes from the actor's object through
 * FUN_00334434, and unk_15E starts at 150 (mm's 100, 30 frames a second). Its last branch lowers the actor before
 * setting unk_15E (mm's after). It takes play as play2, with mm's usual alias where mm's own has `s32 pad;`: play2 goes
 * to every call that takes play whole. */
#include "game/actors/Bg_Hakugin_Elvpole/z_bg_hakugin_elvpole.h"

extern "C" {

#ifdef NON_MATCHING
// 15 words off, one word shorter: the game keeps play in two registers, r5 for the model, mesh and DynaPoly_SetBgActor
// calls and r6 for &play->colCtx.dyna and the switch flag test, where this keeps one.
void BgHakuginElvpole_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    CollisionHeader* colHeader = NULL;
    BgHakuginElvpole* self = (BgHakuginElvpole*)thisx;

    Actor_SetScale(&self->dyna.actor, 0.1f);
    self->model = func_003B9C2C(&self->dyna.actor, play2, 3, 1);
    self->actionFunc = func_80ABD92C;
    DynaPolyActor_Init(&self->dyna, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play2, 1), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play2, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    self->unk_15C = 0;
    self->unk_160 = false;
    if ((BGHAKUGINELVPOLE_GET_SWITCH_FLAG(&self->dyna.actor) != 0x7F) &&
        Flags_GetSwitch(play2, BGHAKUGINELVPOLE_GET_SWITCH_FLAG(&self->dyna.actor))) {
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
