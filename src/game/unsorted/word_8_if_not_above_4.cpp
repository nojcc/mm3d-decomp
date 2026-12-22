/* armcc 5.04 b82 matched TU. */
/* FUN_0043a904 (0x43A904): stores its 64-bit second argument at +8 and returns 1 when it is no more than the word at
 * +4, else returns 0. Written from the game's code. */
#include "global.h"

typedef struct Unk43A904 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ s32 unk_8;
} Unk43A904;

extern "C" {

bool FUN_0043a904(Unk43A904* self, s64 value) {
    if (self->unk_4 < value) {
        return false;
    }
    self->unk_8 = value;
    return true;
}
}
