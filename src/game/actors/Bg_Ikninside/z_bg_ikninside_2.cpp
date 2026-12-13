/* armcc 5.04 b82. NON_MATCHING: see BgIkninside_Init. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikninside/z_bg_ikninside.c.
 * BgIkninside_Init, in its own unit. MM3D's: the model is FUN_001f4fec index 12 and the mesh is
 * FUN_00334434 index 1. There is a second cylinder, and the actor's csId is copied to a byte. */
#include "game/actors/Bg_Ikninside/z_bg_ikninside.h"

extern "C" {

#ifdef NON_MATCHING
// 22 off, one short. The switch flag is one logical shift by 9 where the game shifts left 16 and back,
// and play and the zero are in swapped registers.
void BgIkninside_Init(Actor* thisx, PlayState* play) {
    BgIkninside* self = (BgIkninside*)thisx;
    CollisionHeader* colHeader = NULL;

    Actor_SetScale(&self->dyna.actor, 0.1f);
    self->actionFunc = func_80C072D0;
    DynaPolyActor_Init(&self->dyna, 0);
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 12, NULL);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 1), &colHeader);
    self->unk_2C8 = 0;
    self->unk_2C9 = 0;
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    Collider_InitAndSetCylinder(play, &self->collider, &self->dyna.actor, &sBgIkninsideCylinderInit);
    Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
    Collider_InitAndSetCylinder(play, &self->collider2, &self->dyna.actor, &sBgIkninsideCylinderInit2);
    Collider_UpdateCylinder(&self->dyna.actor, &self->collider2);
    self->csId = self->dyna.actor.csId;
    if (Flags_GetSwitch(play, BG_IKNINSIDE_GET_SWITCH_FLAG(&self->dyna.actor))) {
        Actor_Kill(&self->dyna.actor);
    }
}
#endif
}
