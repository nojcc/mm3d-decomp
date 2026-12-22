/* armcc 5.04 b82 matched TU. */
/* FUN_005a832c (0x5A832C): whether the object at +0x18 exists, its word at +0xC equals the word at +0x10 and its byte
 * at +8 is zero. Written from the game's code. */
#include "global.h"

typedef struct Unk5A832CSub {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ char unk_9[0x3];
    /* 0xC */ u32 unk_C;
} Unk5A832CSub;

typedef struct Unk5A832C {
    /* 0x0 */ char unk_0[0x10];
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ Unk5A832CSub* unk_18;
} Unk5A832C;

extern "C" {

bool FUN_005a832c(Unk5A832C* self) {
    if (self->unk_18 != NULL && self->unk_18->unk_C == self->unk_10 && self->unk_18->unk_8 == 0) {
        return true;
    }
    return false;
}
}
