/* armcc 5.04 b82 matched TU. */
/* FUN_001273b4 (0x1273B4): 0 when its two arguments have the same bytes at +5 and +4 and the same word at +0, else 1
 * (LayoutDrawManager_DrawQueue calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk1273B4 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5;
} Unk1273B4;

extern "C" {

bool FUN_001273b4(Unk1273B4* a, Unk1273B4* b) {
    if (a->unk_5 == b->unk_5 && a->unk_4 == b->unk_4 && a->unk_0 == b->unk_0) {
        return false;
    }
    return true;
}
}
