/* armcc 5.04 b82 matched TU. */
/* FUN_0016b878 (0x16B878): opens the object at +4 and starts it: 1 without a self, 19 or 9 when a step fails.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk16B878 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void* unk_04;
} Unk16B878;

extern "C" {

s32 FUN_0016b878(Unk16B878* self, s32 arg1, s32 arg2) {
    if (self == NULL) {
        return 1;
    }
    if (FUN_0017f3b0(self->unk_04, arg1, arg2, 0) == 0) {
        return 19;
    }
    if (FUN_0017f264(self->unk_04) == 0) {
        return 9;
    }
    return 0;
}
}
