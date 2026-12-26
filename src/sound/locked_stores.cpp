/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d1e08 (0x5D1E08): stores its first argument at +0x164 of its second, when there is one, inside its critical
 * section at +0x168. FUN_005d5784 (0x5D5784): stores its first argument at +0x180 of its second, when there is one,
 * inside its critical section at +0x184. Written from the game's code. */
#include "grezzo/class_0063b148.h"
#include "grezzo/os_scoped_lock.h"

struct Unk5D1E08 {
    /* 0x000 */ char unk_000[0x164];
    /* 0x164 */ void* unk_164;
    /* 0x168 */ OsCriticalSection cs;
};

extern "C" {

void FUN_005d1e08(void* value, Unk5D1E08* obj) {
    if (obj != NULL) {
        OsScopedLock lock(&obj->cs);

        obj->unk_164 = value;
    }
}

void FUN_005d5784(void* value, Unk63B148* obj) {
    if (obj != NULL) {
        OsScopedLock lock(&obj->cs);

        obj->unk_180 = value;
    }
}
}
