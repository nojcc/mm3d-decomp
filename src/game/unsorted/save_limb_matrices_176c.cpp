/* armcc 5.04 b82 matched TU. */
/* FUN_00248370 (0x248370): copies each limb's matrix into the array at +0x176C and returns 0. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk248370 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x1574];
    /* 0x176C */ MtxF limbMatrices[1];
} Unk248370;

extern "C" {

s32 FUN_00248370(PlayState* play, s32 limbIndex, MtxF* mtx, Unk248370* self) {
    FUN_001fe8a0(&self->limbMatrices[limbIndex], mtx);
    return 0;
}
}
