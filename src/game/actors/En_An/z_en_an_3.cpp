/* armcc 5.04 b82 matched TU. */
/* FUN_0029c824 (0x29C824): plays animation 6, then animation 2 at its end. Written from the game's code. */
#include "global.h"
#include "game/actors/En_An/z_en_an.h"

extern "C" {

void FUN_0029c824(EnAn* self, PlayState* play) {
    switch (self->unk_FB2) {
        case 0:
            EnAn_ChangeAnim(self, play, 6);
            self->stateFlags &= ~0x20;
            self->stateFlags |= 0x200;
            self->unk_FB2++;
            break;
        case 1:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
                EnAn_ChangeAnim(self, play, 2);
                self->stateFlags &= ~0x200;
                self->stateFlags |= 0x20;
                self->unk_FB2++;
            }
            break;
    }
}
}
