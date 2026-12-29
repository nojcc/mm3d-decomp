// <new>'s placement new, for the sound code: its compiler has no <new>. With throw(), as there, so the null test before
// the constructor stays.
#ifndef MM3D_SOUND_PLACEMENT_NEW_H
#define MM3D_SOUND_PLACEMENT_NEW_H

#include "types.h"

#ifdef __ARMCC_VERSION
inline void* operator new(size_t, void* memory) throw() {
    return memory;
}
#else
#include <new>
#endif

#endif
