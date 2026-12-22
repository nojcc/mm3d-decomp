/* armcc 5.04 b82 matched TU. */
/* FUN_001b83a8 (0x1B83A8): calls FUN_001b83b8 on the object at +0x1E0 with its second argument, -1 and 0. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk1B83A8 {
    /* 0x0 */ char unk_0[0x1E0];
    /* 0x1E0 */ void* unk_1E0;
} Unk1B83A8;

extern "C" {

void FUN_001b83b8(void* obj, s32 arg1, s32 arg2, s32 arg3); // 0x1B83B8, not read yet

void FUN_001b83a8(Unk1B83A8* self, s32 arg1) {
    FUN_001b83b8(self->unk_1E0, arg1, -1, 0);
}
}
