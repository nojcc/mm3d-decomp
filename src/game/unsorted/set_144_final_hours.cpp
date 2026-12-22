/* armcc 5.04 b82 matched TU. */
/* FUN_00284fb0 (0x284FB0): sets the function at +0x144 to FUN_004ab100 in the final hours or once week event flag 8,
 * 0x40 is set, else clears it. Written from the game's code. */
#include "global.h"

typedef struct Unk284FB0 {
    /* 0x0 */ char unk_0[0x144];
    /* 0x144 */ void* unk_144;
} Unk284FB0;

extern "C" {

s32 FUN_0036cb04(PlayState* play);                // 0x36CB04
void FUN_004ab100(Actor* thisx, PlayState* play); // 0x4AB100

void FUN_00284fb0(Unk284FB0* self, PlayState* play) {
    if (FUN_0036cb04(play) || CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(8, 0x40))) {
        self->unk_144 = (void*)FUN_004ab100;
    } else {
        self->unk_144 = NULL;
    }
}
}
