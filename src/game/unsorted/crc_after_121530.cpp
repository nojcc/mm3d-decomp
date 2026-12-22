/* armcc 5.04 b82 matched TU. */
/* FUN_001090e0 (0x1090E0): runs FUN_00121530, then stores the CRC of its first 0x408 bytes at +0x408. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1090E0 {
    /* 0x0 */ char unk_0[0x408];
    /* 0x408 */ u32 crc;
} Unk1090E0;

extern "C" {

void FUN_00121530(Unk1090E0* self);               // 0x121530
u32 FUN_0017ba9c(void* data, u32 size, u32 seed); // 0x17BA9C

void FUN_001090e0(Unk1090E0* self) {
    FUN_00121530(self);
    self->crc = FUN_0017ba9c(self, 0x408, -1);
}
}
