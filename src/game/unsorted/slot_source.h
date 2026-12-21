// The object FUN_00194bb4 (src/game/unsorted/slot_set.cpp) stores a word of in its caller's slot table; its getter is
// in src/game/unsorted/slot_source.cpp, and armlink's --inline puts the getter's one load in place of each call.
#ifndef MM3D_SLOT_SOURCE_H
#define MM3D_SLOT_SOURCE_H

#include "global.h"

struct Unk194BB4Src {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ void* unk_4C;
};

extern "C" void* Unk194BB4Src_GetUnk4C(Unk194BB4Src* src);

#endif
