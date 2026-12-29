/* armcc 5.04 b82 matched TU. */
/* FUN_001159fc (0x1159FC): counts calls with 0x400 in the word at +0x10 of D_006A39F8, then calls its function at +8
 * with the argument and the word at +0xC, when there is one. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001159fc(s32 id) {
    if (id == 0x400) {
        D_006A39F8.unk_10++;
    }
    if (D_006A39F8.unk_08 != NULL) {
        D_006A39F8.unk_08(id, D_006A39F8.unk_0C);
    }
}
}
