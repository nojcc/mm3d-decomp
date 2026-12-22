/* armcc 5.04 b82 matched TU. */
/* FUN_006069f4 (0x6069F4): starts the text 0x1B8A or 0x1BAE by its argument and the week event flag 131_40. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk6069F4 {
    /* 0x000 */ char unk_000[0x428];
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ char unk_42C[0x18];
    /* 0x444 */ PlayState* play;
} Unk6069F4;

extern "C" {

void FUN_006069f4(Unk6069F4* self, s32 arg1) {
    if (arg1 | CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(131, 0x40))) {
        self->unk_428 = 255;
        Message_StartTextbox(self->play, 0x1B8A, NULL);
        self->play->msgCtx.ocarinaMode = 18;
    } else {
        Message_StartTextbox(self->play, 0x1BAE, NULL);
    }
}
}
