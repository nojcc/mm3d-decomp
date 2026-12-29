/* armcc 5.04 b82 matched TU. */
/* FUN_001c1e8c (0x1C1E8C): passes its argument to FUN_001c1f28 for the first seven entries FUN_0017bfa4 gives. The
 * game's code has the seven calls one after the other. Written from the game's code. */
#include "global.h"

void SfxStopMgr::FUN_001c1e8c(s32 frames) {
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 0), frames);
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 1), frames);
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 2), frames);
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 3), frames);
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 4), frames);
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 5), frames);
    FUN_001c1f28(FUN_0017bfa4(unk_A8, 6), frames);
}
