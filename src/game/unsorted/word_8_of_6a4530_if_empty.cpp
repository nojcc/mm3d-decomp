/* armcc 5.04 b82 matched TU. */
/* FUN_0012f940 (0x12F940): stores its argument in the word at +8 of D_006A4530 when that word is zero. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk6A4530 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ void* unk_8;
} Unk6A4530;

extern "C" {

extern Unk6A4530 D_006A4530;

void FUN_0012f940(void* value) {
    if (D_006A4530.unk_8 == NULL) {
        D_006A4530.unk_8 = value;
    }
}
}
