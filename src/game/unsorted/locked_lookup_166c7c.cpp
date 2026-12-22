/* armcc 5.04 b82 matched TU. */
/* FUN_001562c0 (0x1562C0): returns what FUN_00166c7c returns for +0x10, called inside the critical section at +4.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1562C0 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ OsCriticalSection cs;
    /* 0x10 */ char unk_10[4];
} Unk1562C0;

extern "C" {

void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0
void FUN_00192c40(OsCriticalSection* cs); // 0x192C40
u32 FUN_00166c7c(char* p);                // 0x166C7C

u32 FUN_001562c0(Unk1562C0* self) {
    OsCriticalSection* cs = &self->cs;
    u32 value;

    FUN_00192be0(cs);
    value = FUN_00166c7c(self->unk_10);
    FUN_00192c40(cs);
    return value;
}
}
