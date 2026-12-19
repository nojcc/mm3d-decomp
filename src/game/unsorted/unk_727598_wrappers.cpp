/* armcc 5.04 b82 matched TU. */
/* Calls with the singleton at 0x727598, which FUN_001eea40 returns (its constructor, 0x11F04C, passes
 * SceneGraph.cpp's location). No assert string names the file. The game's tail branches to FUN_0020a8b8 and
 * FUN_001b3094, each the next function, are NOPs (armlink's --branchnop). */
#include "global.h"

extern "C" {

void FUN_0020a898(void* model, s32 arg1) {
    FUN_0020a8b8(FUN_001eea40(), model, arg1);
}

void FUN_001b3074(void* model, s32 arg1) {
    FUN_001b3094(FUN_001eea40(), model, arg1);
}
}
