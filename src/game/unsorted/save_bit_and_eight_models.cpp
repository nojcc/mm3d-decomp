/* armcc 5.04 b82 matched TU. */
/* FUN_003ce9f4 (0x3CE9F4): clears a bit of the save data unless its params are of kind 1, and frees its eight models.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Gakufu/z_en_gakufu.h"

extern "C" {

void FUN_003ce9f4(Actor* thisx) {
    if ((thisx->params & 0xF) != 1) {
        ((u8*)&gCommonData)[0x2E] &= 0xFD;
    }
    EnGakufu* self = (EnGakufu*)thisx;
    for (s32 i = 0; i < 8; i++) {
        func_0048E654(&self->models[i]);
    }
}
}
