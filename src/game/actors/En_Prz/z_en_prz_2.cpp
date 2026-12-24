/* armcc 5.04 b82 matched TU. */
/* FUN_00304698 (0x304698): gives it a random speed and starts FUN_00561ec8. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Prz/z_en_prz.h"

extern "C" {

void FUN_00304698(EnPrz* self) {
    self->actor.speed = Rand_CenteredFloat(1.0f) + 4.0f;
    EnPrz_ChangeAnim(self, 0);
    self->unk_1EA = 1;
    self->actionFunc = FUN_00561ec8;
}

// 0x327E7C, mm's EnPrz_Destroy by the destroy slot of the actor's profile (0x6818AC); mm's is empty, MM3D's frees the
// skeleton.
void FUN_00327e7c(Actor* thisx, PlayState* play) {
    EnPrz* self = (EnPrz*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
