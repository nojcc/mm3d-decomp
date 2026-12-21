/* armcc 5.04 b82 matched TU. */
/* actor_util.cpp, a source file the game's assert strings name (LOC_actor_util_cpp_*). FUN_00208e4c is here by
 * inference (one link to that file's functions), not by a string of its own. It frees the model at *model and counts it
 * down in D_0064FB70[3] (src/game/unsorted/model_slots.cpp counts in [0] and [1]). FUN_002041d8 frees a model given
 * directly, with the same count. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

extern s32 D_0064FB70[4];

void FUN_002041d8(void* model) {
    if (model != NULL) {
        D_0064FB70[3]--;
        FUN_001ee4b4(FUN_001f19e8(), model);
    }
}

void FUN_00208e4c(void** model) {
    if (model == NULL) {
        return;
    }
    if (*model != NULL) {
        D_0064FB70[3]--;
        FUN_001ee4b4(FUN_001f19e8(), *model);
        *model = NULL;
    }
}
}
