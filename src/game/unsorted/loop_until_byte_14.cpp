/* armcc 5.04 b82 matched TU. */
/* FUN_00165970 (0x165970): a sound thread's loop, until the byte at +0x14 is set. No assert string names the file, so
 * the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063b5fc.h"
#include "grezzo/os_scoped_lock.h"

typedef struct Unk165970 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ OsCriticalSection lock;
    /* 0x14 */ u8 unk_14;
} Unk165970;

extern "C" {

void FUN_0017c8f4(Unk19405C* self); // 0x17C8F4
void FUN_0017c82c(Unk19405C* self); // 0x17C82C
void* FUN_0017d1e0(void);           // 0x17D1E0: returns a static object
void FUN_00155c90(void* self);      // 0x155C90: collects the finished command lists

void FUN_00165970(Unk165970* self) {
    while (!self->unk_14) {
        OsCriticalSection* lock;

        FUN_0017c8f4(Unk19405C::FUN_0019405c());
        if (self->unk_14) {
            break;
        }
        lock = &self->lock;
        FUN_00192be0(lock);
        FUN_0017c82c(Unk19405C::FUN_0019405c());
        FUN_00192c40(lock);
        FUN_00155c90(FUN_0017d1e0());
    }
}
}
