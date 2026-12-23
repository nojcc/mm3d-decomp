/* armcc 5.04 b82 matched TU. */
/* FUN_00300dac (0x300DAC): goes back to idling when the animation ends. Written from the game's code. */
#include "global.h"
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

void FUN_00300dac(Boss07* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        Boss07_Wrath_SetupIdle(self, play, 0);
    }
}
}
