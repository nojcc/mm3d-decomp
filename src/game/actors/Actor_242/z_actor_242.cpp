/* armcc 5.04 b82 matched TU. */
/* Actor 0x242's destroy (0x38F23C), which frees the model. Written from the game's code. */
#include "game/actors/Actor_242/z_actor_242.h"

extern "C" {

void FUN_0038f23c(Actor* thisx, PlayState* play) {
    Unk38F23C* self = (Unk38F23C*)thisx;

    func_0048E654(&self->model);
}
}
