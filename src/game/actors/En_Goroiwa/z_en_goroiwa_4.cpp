/* armcc 5.04 b82 matched TU. */
/* FUN_003fb3a4 (0x3FB3A4): frees its collider, effect and models. Written from the game's code. */
#include "game/actors/En_Goroiwa/z_en_goroiwa.h"

extern "C" {

void FUN_003fb3a4(EnGoroiwa* self, PlayState* play) {
    s32 i;

    Collider_DestroyJntSph(play, &self->collider);
    Effect_Destroy(play, self->effectIndex);
    func_0048E654(&self->unk_310);
    for (i = 0; i < 2; i++) {
        func_0048E654(&self->unk_314[i]);
    }
    for (i = 0; i < 2; i++) {
        FUN_00208e4c(&self->unk_328[i]);
    }
}
}
