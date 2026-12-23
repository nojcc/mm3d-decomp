/* armcc 5.04 b82 matched TU. */
/* FUN_0041b588 (0x41B588): as mm's BgTobira01_Init: makes its collision and its model. Written from the game's code. */
#include "global.h"
#include "game/actors/Bg_Tobira01/z_bg_tobira01.h"

extern "C" {

void FUN_0041b588(Actor* thisx, PlayState* play2) {
    BgTobira01* self = (BgTobira01*)thisx;
    PlayState* play = play2;

    DynaPolyActor_Init(&self->dyna, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (struct CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 0, NULL);
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(88, 0x40));
    Actor_SetScale(&self->dyna.actor, 1.0f);
    self->timer = gCommonData.save.isNight;
    self->posYTick = 0;
    self->actionFunc = BgTobira01_Action;
}
}
