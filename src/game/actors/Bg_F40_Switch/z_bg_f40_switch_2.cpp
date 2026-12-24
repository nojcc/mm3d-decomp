/* armcc 5.04 b82 matched TU. */
/* FUN_00473530 (0x473530): mm's BgF40Switch_Init by the actor's profile: sets up its scale, collision and two models.
 * Written from the game's code. */
#include "game/actors/Bg_F40_Switch/z_bg_f40_switch.h"

extern "C" {

void FUN_00473530(BgF40Switch* self, PlayState* play) {
    Actor_ProcessInitChain(&self->dyna.actor, D_0065CD9C);
    self->dyna.actor.scale.y = 0.165f;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 1.0f;
    self->actionFunc = FUN_0058da2c;
    DynaPolyActor_Init(&self->dyna, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (struct CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    FUN_001f4fec(&self->dyna.actor, play, &self->model1, 0, NULL);
    FUN_001f4fec(&self->dyna.actor, play, &self->model2, 1, NULL);
    if (play->unk_CEBC == 0) {
        play->unk_CEB8 = play->gameplayFrames;
        play->unk_CEBC = 1;
    }
}
}
