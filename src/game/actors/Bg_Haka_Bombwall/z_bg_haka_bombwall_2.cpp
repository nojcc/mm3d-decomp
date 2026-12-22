/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Haka_Bombwall/z_bg_haka_bombwall.c:
 * BgHakaBombwall_Init, as FUN_004c7c94, the Init of the actor whose profile is at 0x65CE8C (id 0x1E7,
 * object_haka_obj). A unit of its own: z_bg_haka_bombwall.cpp's NON_MATCHING Init (0x4C81F4) has a func_80BD6260 of
 * its own. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: Init makes the actor
 * model (func_003B9C2C) right after the switch check and takes the collision header from the actor's object through
 * FUN_00334434, and Collider_UpdateCylinder is passed thisx where mm passes &this->dyna.actor (the same pointer; the
 * game sets up the arguments in that order). func_80BD6260 is static: MM3D inlines it. */
#include "game/actors/Bg_Haka_Bombwall/z_bg_haka_bombwall.h"

extern "C" {

static void func_80BD6260(BgHakaBombwall* self) {
    self->actionFunc = FUN_00583730;
}

void FUN_004c7c94(Actor* thisx, PlayState* play) {
    s32 pad;
    BgHakaBombwall* self = (BgHakaBombwall*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, D_0065CEEC);
    DynaPolyActor_Init(&self->dyna, 0);
    Collider_InitCylinder(play, &self->collider);
    if (Flags_GetSwitch(play, BGHAKABOMBWALL_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    self->model = func_003B9C2C(&self->dyna.actor, play, 0, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    Collider_SetCylinder(play, &self->collider, &self->dyna.actor, &D_0065CEB4);
    Collider_UpdateCylinder(thisx, &self->collider);
    func_80BD6260(self);
}

// 0x4E0F9C, mm's BgHakaBombwall_Draw by the draw slot of the actor's profile (0x65CE8C): draws the model with a
// copy of the actor's matrix.
void FUN_004e0f9c(Actor* thisx, PlayState* play) {
    BgHakaBombwall* self = (BgHakaBombwall*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
