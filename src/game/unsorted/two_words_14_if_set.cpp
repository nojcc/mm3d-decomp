/* armcc 5.04 b82 matched TU. */
/* FUN_00152058 (0x152058): stores its second and third arguments at +0x14 and +0x18 and returns 1, or returns 0 when
 * the second is zero. Written from the game's code. */
#include "global.h"

typedef struct Unk152058 {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
} Unk152058;

extern "C" {

bool FUN_00152058(Unk152058* self, u32 arg1, u32 arg2) {
    if (arg1 == 0) {
        return false;
    }
    self->unk_14 = arg1;
    self->unk_18 = arg2;
    return true;
}
}
