/* armcc 5.04 b82 matched TU. */
/* FUN_001e4388 sets D_006890F4.unk_48, and unk_44 to the same value when its first argument is set; callers include
 * Cutscene_ProcessCommands. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" void FUN_001e4388(s32 both, f32 value) {
    D_006890F4.unk_48 = value;
    if (both) {
        D_006890F4.unk_44 = value;
    }
}
