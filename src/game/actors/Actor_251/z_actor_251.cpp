/* armcc 5.04 b82 matched TU. */
/* Actor 0x251's destroy (0x48865C), which frees the model. Written from the game's code. */
#include "game/actors/Actor_251/z_actor_251.h"

extern "C" {

void FUN_0048865c(Actor* thisx, PlayState* play) {
    Unk48865C* self = (Unk48865C*)thisx;

    func_0048E654(&self->model);
}
}
