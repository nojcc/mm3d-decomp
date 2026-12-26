/* armcc 5.04 b82 matched TU. */
/* FUN_00520a2c (0x520A2C): plays its animations 13 and 14 in turn and tells when each ends. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_An/z_en_an.h"

extern "C" {

s32 FUN_00520a2c(EnAn* self, PlayState* play) {
    s32 ended = false;

    switch (self->unk_FB0) {
        case 0:
            EnAn_ChangeAnim(self, play, 13);
            self->unk_FB0++;
            break;
        case 1:
        case 3:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
                self->unk_FB0++;
                ended = true;
            }
            break;
        case 2:
            EnAn_ChangeAnim(self, play, 14);
            self->unk_FB0++;
            break;
    }
    return ended;
}
}
