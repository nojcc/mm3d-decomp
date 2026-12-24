/* armcc 5.04 b82 matched TU. */
/* Actor 0x249's Init (0x4C8100), which sets up its scale, collider, shadow and model, and the draw it stores at +0x254
 * (0x508664), which sets the model's matrix and draws it; and its destroy (0x4C81E4), which frees the model. Written
 * from the game's code. */
#include "game/actors/Actor_249/z_actor_249.h"

extern "C" {

void FUN_004c8100(Unk4C8100* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, D_0065DAC0);
    self->actor.shape.rot.y = self->actor.world.rot.y = Rand_Next() >> 16;
    self->actor.terminalVelocity = -200.0f;
    Actor_SetScale(&self->actor, D_0065DA68);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &D_0065DA74);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &D_0065DA6C);
    self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
    self->actor.shape.shadowScale = 23.0f;
    self->actor.shape.yOffset = 1100.0f;
    self->model = func_003B9C2C(&self->actor, play, 0, 1);
    self->actionFunc = FUN_00528848;
    self->drawFunc = FUN_00508664;
}

void FUN_00508664(Unk4C8100* self, PlayState* play) {
    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
}

void FUN_004c81e4(Actor* thisx, PlayState* play) {
    Unk4C8100* self = (Unk4C8100*)thisx;

    func_0048E654(&self->model);
}
}
