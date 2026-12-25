/* armcc 5.04 b82 matched TU. */
/* FUN_0017def4 (0x17DEF4): sets the animation of the model's skeleton player, if it has one. Written from the game's
 * code; no assert string names the file. */
#include "grezzo/anim_player_factories.h"

extern "C" {

void FUN_0017def4(Model* self, CsabResource* anim) {
    if (self->skelPlayer != NULL) {
        self->skelPlayer->SetAnim(anim);
    }
}
}
