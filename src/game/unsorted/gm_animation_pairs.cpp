/* armcc 5.04 b82 matched TU. */
/* FUN_0043f760 (0x43F760): changes to animation 19, then to 15 once it is done; returns whether it did the last.
 * FUN_004ad154 (0x4AD154): changes to animation 22, then to 10 with its blink once it is done; returns whether it
 * did the last. Written from the game's code. */
#include "game/actors/En_Gm/z_en_gm.h"

extern "C" {

s32 FUN_0043f760(EnGm* self, PlayState* play) {
    s32 done = false;

    switch (self->unk_3E0) {
        case 0:
            EnGm_ChangeAnim(self, play, 19);
            self->unk_3E0++;
            break;
        case 1:
            if (self->unk_F28 != NULL) {
                EnGm_ChangeAnim(self, play, 15);
                self->unk_3E0 = 0;
                done = true;
            }
            break;
    }
    return done;
}

s32 FUN_004ad154(EnGm* self, PlayState* play) {
    s32 done = false;

    switch (self->unk_3E0) {
        case 0:
            EnGm_ChangeAnim(self, play, 22);
            self->unk_3E0++;
            break;
        case 1:
            if (self->unk_F28 != NULL) {
                EnGm_ChangeAnim(self, play, 10);
                self->unk_3E0 = 0;
                self->unk_3C8 = 3;
                self->unk_3CA = 3;
                self->unk_3CC = 12;
                done = true;
            }
            break;
    }
    return done;
}
}
