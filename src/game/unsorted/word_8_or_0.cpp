/* armcc 5.04 b82 matched TU. */
/* FUN_00181f5c (0x181F5C): the word at +8, 0 with no object. FUN_00181f68 wraps at it. Written from the game's
 * code. */
#include "global.h"

struct Unk181F68 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
};

extern "C" {

u32 FUN_00181f5c(Unk181F68* self) {
    if (self == NULL) {
        return 0;
    }
    return self->unk_8;
}
}
