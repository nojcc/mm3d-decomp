/* armcc 5.04 b82 matched TU. */
/* FUN_00521e00 (0x521E00): skips its first step with the mask 2 on or with 55_20, else waits a step with a flag set;
 * then changes to the animation 20. Written from the game's code. */
#include "global.h"
#include "game/actors/En_An/z_en_an.h"

extern "C" {

s32 FUN_00521e00(EnAn* self, PlayState* play) {
    s32 ret = false;

    switch (self->unk_FB0) {
        case 0:
            if (Player_GetMask(play) != 2 && !CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(55, 0x20))) {
                self->stateFlags |= 0x4000;
                self->unk_FB0++;
                ret = true;
                break;
            }
            self->unk_FB0++;
        case 1:
            self->stateFlags &= ~0x4020;
            self->stateFlags |= 0x200;
            EnAn_ChangeAnim(self, play, 20);
            self->unk_FB0++;
            ret = true;
            break;
    }
    return ret;
}
}
