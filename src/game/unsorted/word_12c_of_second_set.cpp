/* armcc 5.04 b82 matched TU. */
/* FUN_0034826c (0x34826C): whether the word at +0x12C of its second argument is nonzero. Written from the game's code.
 */
#include "global.h"

typedef struct Unk34826C {
    /* 0x000 */ char unk_000[0x12C];
    /* 0x12C */ void* unk_12C;
} Unk34826C;

extern "C" {

bool FUN_0034826c(void* arg0, Unk34826C* arg1) {
    return arg1->unk_12C != NULL;
}
}
