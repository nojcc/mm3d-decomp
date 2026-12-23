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
}
