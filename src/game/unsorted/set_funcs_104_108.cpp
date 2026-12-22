/* armcc 5.04 b82 matched TU. */
/* FUN_0015e814 (0x15E814): stores FUN_001720e8 and FUN_00174264 at +0x104 and +0x108, calls FUN_0015e728, then
 * FUN_00160b9c with +0x358, and sets the byte at +0x13C to 2. Written from the game's code. */
#include "global.h"

typedef struct Unk15E814 {
    /* 0x0 */ char unk_0[0x104];
    /* 0x104 */ void* unk_104;
    /* 0x108 */ void* unk_108;
    /* 0x10C */ char unk_10C[0x30];
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ char unk_13D[0x21B];
    /* 0x358 */ u32 unk_358;
} Unk15E814;

extern "C" {

void FUN_001720e8(void);                  // 0x1720E8
void FUN_00174264(void);                  // 0x174264
void FUN_0015e728(void);                  // 0x15E728
void FUN_00160b9c(void* self, void* dst); // 0x160B9C

void FUN_0015e814(Unk15E814* self) {
    self->unk_104 = (void*)FUN_001720e8;
    self->unk_108 = (void*)FUN_00174264;
    FUN_0015e728();
    FUN_00160b9c(self, &self->unk_358);
    self->unk_13C = 2;
}
}
