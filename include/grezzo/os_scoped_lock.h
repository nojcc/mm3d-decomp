// nn::os's critical section entered for a scope (include/z3Dgfx.h OsCriticalSection): the constructor enters it and
// the destructor leaves it, both inlined to the two calls.
#ifndef MM3D_GREZZO_OS_SCOPED_LOCK_H
#define MM3D_GREZZO_OS_SCOPED_LOCK_H

#include "global.h"

extern "C" void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0: enter
extern "C" void FUN_00192c40(OsCriticalSection* cs); // 0x192C40: leave (src/game/unsorted/os_critical_section.cpp)

struct OsScopedLock {
    OsScopedLock(OsCriticalSection* lock) : cs(lock) {
        FUN_00192be0(cs);
    }
    ~OsScopedLock() {
        FUN_00192c40(cs);
    }

    OsCriticalSection* cs;
};

// The same, but it enters through the constructor's argument, not the member: FUN_00162100's code.
struct OsScopedLockArg {
    OsScopedLockArg(OsCriticalSection* lock) : cs(lock) {
        FUN_00192be0(lock);
    }
    ~OsScopedLockArg() {
        FUN_00192c40(cs);
    }

    OsCriticalSection* cs;
};

#endif
