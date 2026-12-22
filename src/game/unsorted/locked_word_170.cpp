/* armcc 5.04 b82 matched TU. */
/* FUN_00136240 (0x136240): returns the word at +0x170, read inside the critical section at +0x17C. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk136240 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ u32 unk_170;
    /* 0x174 */ char unk_174[0x8];
    /* 0x17C */ OsCriticalSection cs;
} Unk136240;

extern "C" {

void FUN_00192be0(OsCriticalSection* cs); // 0x192BE0
void FUN_00192c40(OsCriticalSection* cs); // 0x192C40

u32 FUN_00136240(Unk136240* self) {
    u32 value;

    FUN_00192be0(&self->cs);
    value = self->unk_170;
    FUN_00192c40(&self->cs);
    return value;
}
}
