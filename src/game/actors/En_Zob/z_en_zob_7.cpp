/* armcc 5.04 b82 matched TU. */
/* FUN_00283848 (0x283848): waits, and once a week event is set starts FUN_002ee9ec. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

void FUN_00283848(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_79_01)) {
        self->actionFunc = FUN_002ee9ec;
        EnZob_ChangeAnim(self, 0, 2, -5.0f);
        self->unk_304 = 5;
    }
}
}
