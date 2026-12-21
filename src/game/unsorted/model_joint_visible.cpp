/* armcc 5.04 b82 matched TU. */
/* FUN_00219a10 shows (FUN_0021aa04) or hides (FUN_0021aa14) joint `jointIndex` of the model its object keeps at
 * +0x368, and does nothing for joint -1; called from 0x200538 and 0x20111C. Written from the game's code; no assert
 * string names the file. */
#include "global.h"

extern "C" {

struct Unk219A10 {
    /* 0x000 */ char unk_000[0x368];
    /* 0x368 */ Model* model;
};

void FUN_00219a10(Unk219A10* self, s32 jointIndex, s32 show) {
    if (jointIndex == -1) {
        return;
    }
    if (show) {
        FUN_0021aa04(self->model, jointIndex);
    } else {
        FUN_0021aa14(self->model, jointIndex);
    }
}
}
