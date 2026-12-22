/* armcc 5.04 b82 matched TU. */
/* FUN_0060a15c (0x60A15C): returns minus the word 16 bytes before its block plus 0x40, read inside the critical section
 * at +0x58, or 0 when there is no block. Written from the game's code. */
#include "global.h"

typedef struct Unk60A15C {
    /* 0x0 */ char unk_0[0x58];
    /* 0x58 */ OsCriticalSection* cs;
} Unk60A15C;

extern "C" {

void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0
void FUN_00192c40(OsCriticalSection* cs); // 0x192C40

s32 FUN_0060a15c(Unk60A15C* self, u32* block) {
    s32 value = 0;

    if (block != NULL) {
        FUN_00192be0(self->cs);
        value = -(block[-4] + 0x40);
        FUN_00192c40(self->cs);
    }
    return value;
}
}
