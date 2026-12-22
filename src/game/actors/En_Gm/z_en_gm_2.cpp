/* armcc 5.04 b82 matched TU. */
/* FUN_00412ae4 (0x412AE4): changes to the animation 17, then to 18 once it has ended, and goes to its next action.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Gm/z_en_gm.h"

typedef struct Unk412AE4 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCF4];
    /* 0xEEC */ s16 step;
    /* 0xEEE */ char unk_EEE[0x2];
    /* 0xEF0 */ void* actionFunc;
    /* 0xEF4 */ char unk_EF4[0x34];
    /* 0xF28 */ s32 unk_F28;
    /* 0xF2C */ char unk_F2C[0x2];
    /* 0xF2E */ u8 unk_F2E;
} Unk412AE4;

extern "C" {

s32 FUN_00412ae4(Unk412AE4* self, PlayState* play) {
    s32 done = false;

    switch (self->step) {
        case 0:
            EnGm_ChangeAnim((EnGm*)self, play, 17);
            if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(132, 0x10))) {
                self->unk_F2E = 0;
            }
            self->step++;
            break;
        case 1:
            if (self->unk_F28 != 0) {
                EnGm_ChangeAnim((EnGm*)self, play, 18);
                self->step = 0;
                done = true;
                self->actionFunc = (void*)FUN_0046bfb8;
            }
            break;
    }
    return done;
}
}
