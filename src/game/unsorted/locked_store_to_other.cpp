/* armcc 5.04 b82 matched TU. */
/* FUN_005d1e08 (0x5D1E08): stores its first argument at +0x164 of its second, when there is one, inside its critical
 * section at +0x168. FUN_005d5784 (0x5D5784): stores its first argument at +0x180 of its second, when there is one,
 * inside its critical section at +0x184. Written from the game's code. */
#include "global.h"

typedef struct Unk5D1E08 {
    /* 0x000 */ char unk_000[0x164];
    /* 0x164 */ void* unk_164;
    /* 0x168 */ OsCriticalSection cs;
} Unk5D1E08;

typedef struct Unk5D5784 {
    /* 0x000 */ char unk_000[0x180];
    /* 0x180 */ void* unk_180;
    /* 0x184 */ OsCriticalSection cs;
} Unk5D5784;

extern "C" {

void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0
void FUN_00192c40(OsCriticalSection* cs); // 0x192C40

void FUN_005d1e08(void* value, Unk5D1E08* obj) {
    if (obj != NULL) {
        OsCriticalSection* cs = &obj->cs;

        FUN_00192be0(cs);
        obj->unk_164 = value;
        FUN_00192c40(cs);
    }
}

void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0
void FUN_00192c40(OsCriticalSection* cs); // 0x192C40

void FUN_005d5784(void* value, Unk5D5784* obj) {
    if (obj != NULL) {
        OsCriticalSection* cs = &obj->cs;

        FUN_00192be0(cs);
        obj->unk_180 = value;
        FUN_00192c40(cs);
    }
}
}
