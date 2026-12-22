/* armcc 5.04 b82 matched TU. */
/* FUN_001c10e0 (0x1C10E0): writes its third argument and a 0 byte through its second, and returns 0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1C10E0 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u8 unk_4;
} Unk1C10E0;

extern "C" {

s32 FUN_001c10e0(void* arg0, Unk1C10E0* out, u32 value) {
    out->unk_0 = value;
    out->unk_4 = false;
    return false;
}
}
