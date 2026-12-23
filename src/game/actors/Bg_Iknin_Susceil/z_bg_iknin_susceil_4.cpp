/* armcc 5.04 b82 matched TU. */
/* FUN_004c8020 (0x4C8020): sets up its looping material animation and collision, and starts FUN_005780e4. Written from
 * the game's code. */
#include "game/actors/Bg_Iknin_Susceil/z_bg_iknin_susceil.h"

class BgIkninSusceilAnim {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void SetAnim(struct CmabResource* anim);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void SetLoop(s32 loop);
};
extern "C" {

void FUN_004c8020(BgIkninSusceil* self, PlayState* play) {
    Actor_ProcessInitChain(&self->dyna.actor, D_0065D998);
    DynaPolyActor_Init(&self->dyna, 1);
    CmabResource* anim = FUN_001f269c(FUN_001f4fec(&self->dyna.actor, play, &self->model, 10, 0), 0);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetLoop(true);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
    self->actionFunc = FUN_005780e4;
}
}
