/* armcc 5.04 b82 matched TU. */
/* FUN_005f230c (0x5F230C): whether the word at +0xC of the object at +0x23C is nonzero. Written from the game's code.
 */
#include "global.h"

typedef struct Unk5F230CSub {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ void* unk_C;
} Unk5F230CSub;

typedef struct Unk5F230C {
    /* 0x0 */ char unk_0[0x23C];
    /* 0x23C */ Unk5F230CSub* unk_23C;
} Unk5F230C;

extern "C" {

bool FUN_005f230c(Unk5F230C* self) {
    return self->unk_23C->unk_C != NULL;
}
}
