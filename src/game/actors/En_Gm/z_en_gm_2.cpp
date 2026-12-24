/* armcc 5.04 b82 matched TU. */
/* FUN_00412ae4 (0x412AE4): changes to the animation 17, then to 18 once it has ended, and goes to its next action.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Gm/z_en_gm.h"

extern "C" {

s32 FUN_00412ae4(EnGm* self, PlayState* play) {
    s32 done = false;

    switch (self->unk_3E0) {
        case 0:
            EnGm_ChangeAnim(self, play, 17);
            if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(132, 0x10))) {
                self->unk_F2E = 0;
            }
            self->unk_3E0++;
            break;
        case 1:
            if (self->unk_F28 != NULL) {
                EnGm_ChangeAnim(self, play, 18);
                self->unk_3E0 = 0;
                done = true;
                self->msgScriptCallback = (EnGmMsgScriptCallback)FUN_0046bfb8;
            }
            break;
    }
    return done;
}
}
