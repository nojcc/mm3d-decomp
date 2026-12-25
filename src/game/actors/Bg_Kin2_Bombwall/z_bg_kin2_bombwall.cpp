/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Kin2_Bombwall/z_bg_kin2_bombwall.c: BgKin2Bombwall_Init, the init slot of
 * the actor's profile (0x65DB88). Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * the collision header comes from the actor's object through FUN_0048e800 and FUN_0060a6f8, and Init makes the actor
 * model (func_003B9C2C) last. The collider's address is written out where mm keeps it in a local, and
 * the actor is reached through thisx throughout, where mm writes this->dyna.actor.
 * BgKin2Bombwall_SetupWait is static because MM3D inlines it. sBgKin2BombwallInitChain and
 * sBgKin2BombwallCylinderInit are placed at their addresses (symbols/data.csv). */
#include "game/actors/Bg_Kin2_Bombwall/z_bg_kin2_bombwall.h"

extern "C" {

static void BgKin2Bombwall_SetupWait(BgKin2Bombwall* self) {
    self->actionFunc = BgKin2Bombwall_Wait;
}

void BgKin2Bombwall_Init(Actor* thisx, PlayState* play) {
    BgKin2Bombwall* self = (BgKin2Bombwall*)thisx;

    Actor_ProcessInitChain(thisx, sBgKin2BombwallInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    Collider_InitCylinder(play, &self->collider);
    if (Flags_GetSwitch(play, BG_KIN2_BOMBWALL_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(thisx);
        return;
    }

    DynaPolyActor_LoadMesh(play, &self->dyna, FUN_0060a6f8(FUN_0048e800(thisx, play), 0));
    Collider_SetCylinder(play, &self->collider, thisx, &sBgKin2BombwallCylinderInit);
    Collider_UpdateCylinder(thisx, &self->collider);
    Actor_SetFocus(thisx, 60.0f);
    BgKin2Bombwall_SetupWait(self);
    self->model = func_003B9C2C(thisx, play, 1, 1);
}
}
