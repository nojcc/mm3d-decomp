/* armcc 5.04 b82 matched TU. */
/* FUN_00124688 (0x124688): stores its two arguments in the words at +4 and +8 of D_006A4514. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk6A4514 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk6A4514;

extern "C" {

extern Unk6A4514 D_006A4514;

void FUN_00124688(u32 arg0, u32 arg1) {
    D_006A4514.unk_4 = arg0;
    D_006A4514.unk_8 = arg1;
}
}
