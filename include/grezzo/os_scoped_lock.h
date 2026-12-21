// nn::os's critical section entered for a scope (include/z3Dgfx.h OsCriticalSection): the constructor enters it and
// the destructor leaves it, both inlined to the two calls.
#ifndef MM3D_GREZZO_OS_SCOPED_LOCK_H
#define MM3D_GREZZO_OS_SCOPED_LOCK_H

#include "global.h"

extern "C" void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0: enter
extern "C" void FUN_00192c40(OsCriticalSection* cs); // 0x192C40: leave (src/game/unsorted/os_critical_section.cpp)

struct OsScopedLock {
    OsScopedLock(OsCriticalSection* cs) : cs(cs) {
        FUN_00192be0(cs);
    }
    ~OsScopedLock() {
        FUN_00192c40(cs);
    }

    OsCriticalSection* cs;
};

#endif
