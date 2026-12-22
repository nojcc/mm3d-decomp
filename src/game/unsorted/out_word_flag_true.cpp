/* armcc 5.04 b82 matched TU. */
/* FUN_001cfcf4 (0x1CFCF4): writes its third argument and a 1 byte through its second, and returns 1. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1CFCF4 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u8 unk_4;
} Unk1CFCF4;

extern "C" {

s32 FUN_001cfcf4(void* arg0, Unk1CFCF4* out, u32 value) {
    out->unk_0 = value;
    out->unk_4 = true;
    return true;
}
}
