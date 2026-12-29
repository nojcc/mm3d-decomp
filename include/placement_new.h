// Placement new without throw(), so that armcc adds no null test before the constructor. The game has none at the sites
// that use this one (En_Elf's skeletons, the class at 0x63CC14's pictures); elsewhere it has the test, which <new>'s
// gives.
#ifndef MM3D_PLACEMENT_NEW_H
#define MM3D_PLACEMENT_NEW_H

#include "types.h"

#ifdef __ARMCC_VERSION
inline void* operator new(size_t, void* memory) {
    return memory;
}
#else
#include <new>
#endif

#endif
