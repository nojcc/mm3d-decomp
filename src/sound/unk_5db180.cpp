/* RVCT 4.1 b1049 matched TU. */
/* FUN_005db180 (0x5DB180): takes size bytes from the sound memory's pool, in its critical section, with the callback
 * that tells the sound thread when they are given back. Nothing calls it; its callback, FUN_005db13c (commands.cpp),
 * puts a command in the sound thread's list. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"
#include "sound/command.h"

struct Unk5DB180 {
    void* Alloc(u32 size, Unk5DAE64Callback callback, void* arg);

    /* 0x00 */ u32 unk_00;
    /* 0x04 */ OsCriticalSection cs;
    /* 0x10 */ struct Unk5DAE64* unk_10;
};

inline void* Unk5DB180::Alloc(u32 size, Unk5DAE64Callback callback, void* arg) {
    OsScopedLock lock(&cs);

    return FUN_005dae64(&unk_10, size, callback, arg);
}

extern "C" {

void* FUN_005db180(Unk5DB180* self, u32 size) {
    OsScopedLock lock(&self->cs);

    return self->Alloc(size, FUN_005db13c, NULL);
}
}
