/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz_Brock/z_en_wiz_brock.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnWizBrock_Init, the init slot of the actor's profile (0x68757C, actor 0xF9), makes two models with FUN_001f4fec
 *   (1 and 3 of the object's), its mesh is FUN_00334434(actor, play, 0) where mm's is gWizrobePlatformCol, it stores
 *   the scale x first (mm's z first), sets bit 3 of the byte at actor+0x20, which mm's Actor does not have, and sets
 *   the action last. It takes play as play2 with mm's alias for it (mm's function has none): play2 goes to every call
 *   that takes play whole.
 * - FUN_00464130, mm's EnWizBrock_Destroy by the profile's destroy slot, also frees both models.
 * EnWizBrock_SetupUpdateStatus is the action EnWizBrock_Init sets, and FUN_005703dc, which it sets, is mm's
 * EnWizBrock_UpdateStatus. The profile's update slot is FUN_004a6c20 (run_action_collision_toggle.cpp in
 * src/game/unsorted). sPlatformIndex is placed at its address (symbols/data.csv). */
#include "game/actors/En_Wiz_Brock/z_en_wiz_brock.h"

extern "C" {

s16 sPlatformIndex = 0;

void EnWizBrock_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnWizBrock* self = (EnWizBrock*)thisx;
    CollisionHeader* colHeader = NULL;

    DynaPolyActor_Init(&self->dyna, 0);
    FUN_001f4fec(&self->dyna.actor, play2, &self->model, 1, 0);
    FUN_001f4fec(&self->dyna.actor, play2, &self->centerModel, 3, 0);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play2, 0), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play2, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    self->dyna.actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->dyna.actor.colChkInfo.health = 3;
    self->unk_212 = 0;
    Actor_SetScale(&self->dyna.actor, 0.01f);
    self->platformIndex = sPlatformIndex++;
    self->dyna.actor.scale.z = self->dyna.actor.scale.y = self->dyna.actor.scale.x = 0.01f;
    self->alpha = 255.0f;
    self->dyna.actor.unk_020[0] |= 8;
    self->actionFunc = EnWizBrock_SetupUpdateStatus;
}

void FUN_00464130(Actor* thisx, PlayState* play) {
    EnWizBrock* self = (EnWizBrock*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
    FUN_004d196c(self, &self->centerModel, NULL);
}

void EnWizBrock_SetupUpdateStatus(EnWizBrock* self, PlayState* play) {
    self->actionFunc = FUN_005703dc;
}
}
