/* RVCT 4.1 b1049 matched TU. */
/* FUN_005daa34 (0x5DAA34): starts a voice's release, once, and sets its state to 4. Written from the game's code. */
#include "global.h"
#include "sound/track.h"

void FUN_005daa34(Unk63B520Node* self) {
    if (self->unk_139 != 0) {
        return;
    }
    if (self->unk_094.unk_00 != 4) {
        if (self->unk_1A8 != NULL && self->unk_138 == 0) {
            FUN_001da174(self->unk_1A8, 1);
        }
        self->unk_094.unk_00 = 4;
    }
    self->unk_134 = 0;
}
