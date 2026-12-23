/* armcc 5.04 b82 matched TU. */
/* FUN_002f0150 (0x2F0150): turns the limb 4 by the angle at +0xADE. Written from the game's code. */
#include "global.h"

typedef struct Unk2F0150 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8E6];
    /* 0xADE */ s16 unk_ADE;
} Unk2F0150;

extern "C" {

s32 FUN_002f0150(PlayState* play, s32 limbIndex, MtxF* mtx, Unk2F0150* self) {
    if (limbIndex == 4) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_ADE));
    }
    return 0;
}
}
