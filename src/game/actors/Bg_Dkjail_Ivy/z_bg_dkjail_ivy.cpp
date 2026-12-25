/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dkjail_Ivy/z_bg_dkjail_ivy.c.
 * BgDkjailIvy_WaitForCut. `this` is `self`. Queue takes 1, and the cutscene setup is inlined as the action store.
 * BgDkjailIvy_Init (0x4730D4): MM3D takes the collision header from the actor's object (FUN_00334434) and makes the
 * ivy's model (FUN_001f4fec); it reaches the actor through thisx throughout, where mm writes this->dyna.actor.
 * BgDkjailIvy_SetupWaitForCut is static because MM3D inlines it. sBgDkjailIvyInitChain and sBgDkjailIvyCylinderInit
 * are placed at their addresses (symbols/data.csv). */
#include "game/actors/Bg_Dkjail_Ivy/z_bg_dkjail_ivy.h"

extern "C" {

static void BgDkjailIvy_SetupWaitForCut(BgDkjailIvy* self) {
    self->actionFunc = BgDkjailIvy_WaitForCut;
}

void BgDkjailIvy_Init(Actor* thisx, PlayState* play) {
    BgDkjailIvy* self = (BgDkjailIvy*)thisx;

    Actor_ProcessInitChain(thisx, sBgDkjailIvyInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    Collider_InitCylinder(play, &self->collider);

    if (Flags_GetSwitch(play, BG_DKJAIL_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(thisx);
        return;
    }

    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(thisx, play, 0));
    FUN_001f4fec(thisx, play, &self->model, 1, NULL);
    Collider_SetCylinder(play, &self->collider, thisx, &sBgDkjailIvyCylinderInit);
    Collider_UpdateCylinder(thisx, &self->collider);
    self->alpha = 255;
    BgDkjailIvy_SetupWaitForCut(self);
}

void BgDkjailIvy_WaitForCut(BgDkjailIvy* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        self->actionFunc = BgDkjailIvy_BeginCutscene;
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
}
