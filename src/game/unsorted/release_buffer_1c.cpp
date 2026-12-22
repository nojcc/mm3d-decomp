/* armcc 5.04 b82 matched TU. */
/* FUN_00493a88 (0x493A88): calls FUN_0020af54 on the word at +0x18 of its second argument with 0, then frees the buffer
 * at +0x1C from the heap at DAT_0072f7f0 and clears it. Written from the game's code. */
#include "global.h"

typedef struct Unk493A88Sub {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ char* unk_4;
    /* 0x8 */ void* unk_8;
} Unk493A88Sub;

typedef struct Unk493A88 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk493A88Sub sub;
} Unk493A88;

extern "C" {

void FUN_0020af54(char* self, u32 value); // 0x20AF54
void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_00493a88(void* self, Unk493A88* p) {
    Unk493A88Sub* sub = &p->sub;

    FUN_0020af54(sub->unk_4, 0);
    FUN_001dace8(DAT_0072f7f0, sub->unk_8);
    sub->unk_8 = NULL;
}
}
