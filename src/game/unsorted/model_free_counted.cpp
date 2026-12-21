/* armcc 5.04 b82 matched TU. */
/* FUN_003e2d88 (0x3E2D88): frees a model given directly, counting down both D_0064FB70[0] and [1] as func_0048E654
 * (model_slots.cpp) does for a slot (callers 0x2DF27C, three times, and 0x38FAC0). Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

extern s32 D_0064FB70[2];

void FUN_003e2d88(void* model) {
    if (model == NULL) {
        return;
    }
    D_0064FB70[0]--;
    D_0064FB70[1]--;
    FUN_001ee4b4(FUN_001f19e8(), model);
}
}
