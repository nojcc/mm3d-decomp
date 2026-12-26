/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d1e08 (0x5D1E08): stores its first argument at +0x164 of its second, when there is one, inside its critical
 * section at +0x168. FUN_005d5784 (0x5D5784): stores its first argument at +0x180 of its second, when there is one,
 * inside its critical section at +0x184. Written from the game's code. */
#include "grezzo/os_scoped_lock.h"
#include "sound/archive.h"

extern "C" {

void FUN_005d1e08(void* stream, void* owner) {
    if (owner != NULL) {
        Unk63B204* obj = (Unk63B204*)owner;
        OsScopedLock lock(&obj->cs);

        obj->unk_164 = stream;
    }
}

void FUN_005d5784(void* stream, void* owner) {
    if (owner != NULL) {
        Unk63B444* obj = (Unk63B444*)owner;
        OsScopedLock lock(&obj->cs);

        obj->unk_180 = stream;
    }
}
}
