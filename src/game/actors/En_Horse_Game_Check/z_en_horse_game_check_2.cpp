/* armcc 5.04 b82 matched TU. */
/* EnHorseGameCheck_Destroy (0x4EA634): mm's EnHorseGameCheck_Destroy: runs the type's destroy and frees the model.
 * Written from the game's code. */
#include "game/actors/En_Horse_Game_Check/z_en_horse_game_check.h"

extern "C" {

void EnHorseGameCheck_Destroy(Actor* thisx, PlayState* play) {
    EnHorseGameCheck* self = (EnHorseGameCheck*)thisx;

    if (D_808F9C34[self->unk_15C] != NULL) {
        D_808F9C34[self->unk_15C](self, play);
    }
    if (self->model != NULL) {
        FUN_004d196c(thisx, &self->model, NULL);
    }
}
}
