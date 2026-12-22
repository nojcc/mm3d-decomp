/* armcc 5.04 b82 matched TU. */
/* FUN_004e8160 (0x4E8160): calls FUN_0017de20 with 1 and FUN_0017deac with 0x202, 0 and 255 on the object at +0x17C of
 * its second argument, and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk4E8160 {
    /* 0x0 */ char unk_0[0x17C];
    /* 0x17C */ void* unk_17C;
} Unk4E8160;

extern "C" {

void FUN_0017de20(void* p, s32 value);           // 0x17DE20
void FUN_0017deac(void* p, s32 a, s32 b, s32 c); // 0x17DEAC

s32 FUN_004e8160(void* self, Unk4E8160* other) {
    FUN_0017de20(other->unk_17C, 1);
    FUN_0017deac(other->unk_17C, 0x202, 0, 255);
    return 1;
}
}
