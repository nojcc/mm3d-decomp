/* armcc 5.04 b82 matched TU. */
/* FUN_0046c0dc (0x46C0DC): when the timer at +0x226 is 0, stops the cutscene at +0x224 and sets the action to
 * func_80BC4530; then counts the timer down. Written from the game's code. */
#include "game/actors/Bg_F40_Block/z_bg_f40_block.h"

extern "C" {

void FUN_0046c0dc(BgF40Block* self) {
    if (self->timer == 0) {
        CutsceneManager_Stop(self->csId);
        self->actionFunc = func_80BC4530;
    }
    self->timer--;
}
}
