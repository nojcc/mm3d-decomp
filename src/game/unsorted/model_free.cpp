/* armcc 5.04 b82 matched TU. */
/* FUN_00511728 frees the model at *model through the maker FUN_001f19e8 returns and clears the pointer, with none of
 * the NULL tests or counts of FUN_00208e4c (src/game/actor_util.cpp). Written from the game's code; no assert string
 * names the file. */
#include "global.h"

extern "C" void FUN_00511728(void** model) {
    void* m = *model;

    FUN_001ee4b4(FUN_001f19e8(), m);
    *model = NULL;
}
