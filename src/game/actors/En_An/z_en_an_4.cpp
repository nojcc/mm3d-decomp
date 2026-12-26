/* armcc 5.04 b82 matched TU. */
/* FUN_002d3224 (0x2D3224): plays animation 3, then animation 2 at its end. FUN_004188e8 (0x4188E8): plays animation
 * 4, then animation 2 at its end. Written from the game's code. */
#include "global.h"
#include "game/actors/En_An/z_en_an.h"

extern "C" {

void FUN_002d3224(EnAn* self, PlayState* play) {
    switch (self->unk_FB2) {
        case 0:
            EnAn_ChangeAnim(self, play, 3);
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

void FUN_004188e8(EnAn* self, PlayState* play) {
    switch (self->unk_FB2) {
        case 0:
            EnAn_ChangeAnim(self, play, 4);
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
