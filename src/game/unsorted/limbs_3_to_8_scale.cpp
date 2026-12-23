/* armcc 5.04 b82 matched TU. */
/* FUN_0048b8dc (0x48B8DC): scales the limbs 3 to 8 by the float at +0x248. Written from the game's code. */
#include "global.h"

typedef struct Unk48B8DC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x50];
    /* 0x248 */ f32 unk_248;
} Unk48B8DC;

extern "C" {

s32 FUN_0048b8dc(PlayState* play, s32 limbIndex, MtxF* mtx, Unk48B8DC* self) {
    if (limbIndex >= 3 && limbIndex <= 8) {
        FUN_0021d250(mtx, MTXMODE_APPLY, self->unk_248, self->unk_248, self->unk_248);
    }
    return 0;
}
}
