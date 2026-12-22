/* armcc 5.04 b82 matched TU. */
/* FUN_0015b934 (0x15B934): clears the two words of D_006A40C4 and sets the word at +8 of D_007B377C to -1. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk6A40C4 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
} Unk6A40C4;

typedef struct Unk7B377C {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 unk_8;
} Unk7B377C;

extern "C" {

extern Unk6A40C4 D_006A40C4;
extern Unk7B377C D_007B377C;

void FUN_0015b934(void) {
    D_006A40C4.unk_0 = 0;
    D_006A40C4.unk_4 = 0;
    D_007B377C.unk_8 = -1;
}
}
