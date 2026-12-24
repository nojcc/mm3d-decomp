/* armcc 5.04 b82 matched TU. */
/* FUN_004d719c (0x4D719C): frees the models and the draw lists this object's actors share. Written from the game's
 * code. */
#include "global.h"

static void* sLists[4];
static void* sModels[4];

extern "C" {

void FUN_004d719c(void) {
    for (s32 i = 0; i < 4; i++) {
        if (sModels[i] != NULL) {
            FUN_001720e8(sModels[i]);
            FUN_001720e8(sModels[i]);
            FUN_001dace8(D_0072F7F0, sModels[i]);
            sModels[i] = NULL;
        }
        if (sLists[i] != NULL) {
            FUN_001c449c(sLists[i]);
            FUN_001c4514(sLists[i]);
            FUN_001dace8(D_0072F7F0, sLists[i]);
            sLists[i] = NULL;
        }
    }
}
}
