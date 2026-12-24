/* armcc 5.04 b82 matched TU. */
/* FUN_00382330 (0x382330): an action that runs func_80B93A48 and moves to FUN_00259cb8 once bit 2 of unk_30A is
 * clear. Written from the game's code. */
#include "game/actors/En_Zog/z_en_zog.h"

extern "C" {

void FUN_00382330(EnZog* self, PlayState* play) {
    func_80B93A48(self, play);
    if (!(self->unk_30A & 4)) {
        self->actionFunc = FUN_00259cb8;
        self->cueId = -1;
    }
}
}
