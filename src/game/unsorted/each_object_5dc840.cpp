/* armcc 5.04 b82 matched TU. */
/* FUN_005dfc60 (0x5DFC60): calls FUN_005dc840 on each of the count at +4 objects in the array at +8; returns 0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk5DFC60 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 count;
    /* 0x8 */ void** objs;
} Unk5DFC60;

extern "C" {

void FUN_005dc840(void* obj); // 0x5DC840

s32 FUN_005dfc60(Unk5DFC60* self) {
    u32 i;

    for (i = 0; i < self->count; i++) {
        FUN_005dc840(self->objs[i]);
    }
    return 0;
}
}
