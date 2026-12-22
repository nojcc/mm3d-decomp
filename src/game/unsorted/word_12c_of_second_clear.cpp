/* armcc 5.04 b82 matched TU. */
/* FUN_0041a440 (0x41A440): whether the word at +0x12C of its second argument is zero. Written from the game's code. */
#include "global.h"

typedef struct Unk41A440 {
    /* 0x0 */ char unk_0[0x12C];
    /* 0x12C */ void* unk_12C;
} Unk41A440;

extern "C" {

bool FUN_0041a440(void* arg0, Unk41A440* arg1) {
    return arg1->unk_12C == NULL;
}
}
