/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Haka_Bombwall/z_bg_haka_bombwall.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the collision
 * header comes from the actor's object through FUN_0048e800 and FUN_0060a6f8, Init sets the focus 60 units up and makes
 * the actor model (func_003B9C2C) last, and func_80BD6260 is inlined. sBgHakaBombwallInitChain and
 * sBgHakaBombwallCylinderInit are placed at their addresses (symbols/data.csv). */
#include "game/actors/Bg_Haka_Bombwall/z_bg_haka_bombwall.h"

extern "C" {

#ifdef NON_MATCHING
// 9 words off: the actionFunc store and the argument setup for func_003B9C2C are scheduled the other way round,
// and the collision header call's argument setup differs around the game's nop.
static void func_80BD6260(BgHakaBombwall* self) {
    self->actionFunc = func_80BD6274;
}

void BgHakaBombwall_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    BgHakaBombwall* self = (BgHakaBombwall*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sBgHakaBombwallInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    Collider_InitCylinder(play, &self->collider);
    if (Flags_GetSwitch(play, BGHAKABOMBWALL_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    DynaPolyActor_LoadMesh(play, &self->dyna, FUN_0060a6f8(FUN_0048e800(&self->dyna.actor, play), 0));
    Collider_SetCylinder(play, &self->collider, &self->dyna.actor, &sBgHakaBombwallCylinderInit);
    Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
    Actor_SetFocus(&self->dyna.actor, 60.0f);
    func_80BD6260(self);
    self->model = func_003B9C2C(&self->dyna.actor, play, 1, 1);
}
#endif
}
