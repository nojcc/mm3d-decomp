/* armcc 5.04 b82 matched TU. */
/* FUN_0014f248 (0x14F248): frees what D_00687DDC holds. The two calls on each of its five Unk1F202C are NOPs in the
 * game (symbols/removed.csv). Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c740.h"

extern "C" {
void FUN_0014f248(void) {
    if (D_00687DDC.unk_C != NULL) {
        for (s32 i = 0; i < 5; i++) {
            RemovedCall(&D_00687DDC.unk_C[i]);
            RemovedCall(&D_00687DDC.unk_C[i]);
        }
        FUN_001dace8(D_0072F7F0, D_00687DDC.unk_C);
        D_00687DDC.unk_C = NULL;
    }
    if (D_00687DDC.unk_4 != NULL) {
        FUN_001b6574(FUN_001df8b8(), D_00687DDC.unk_4);
        D_00687DDC.unk_4 = NULL;
    }
    if (D_00687DDC.unk_0 != NULL) {
        FUN_001c4514(D_00687DDC.unk_0);
        FUN_001dace8(D_0072F7F0, D_00687DDC.unk_0);
        D_00687DDC.unk_0 = NULL;
    }
}
}
