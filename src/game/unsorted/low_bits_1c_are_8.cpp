/* armcc 5.04 b82 matched TU. */
/* FUN_005495b8 (0x5495B8): whether the low 4 bits of the byte at +0x1C of its third argument are 8. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5495B8 {
    /* 0x0 */ char unk_0[0x1C];
    /* 0x1C */ u8 unk_1C;
} Unk5495B8;

extern "C" {

bool FUN_005495b8(void* arg0, void* arg1, Unk5495B8* arg2) {
    bool result = false;

    if ((arg2->unk_1C & 0xF) == 8) {
        result = true;
    }
    return result;
}
}
