/* armcc 5.04 b82 matched TU. */
/* FUN_00140e10 (0x140E10): drops what the block at +8 holds and sets it from the id 0x208. Written from the game's
 * code. */
#include "global.h"
#include "unk_132c2c.h"
#include "grezzo/class_0063bc80.h"

typedef struct Unk140E10 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Unk132C2C unk_08;
} Unk140E10;

extern "C" {

void FUN_00140e10(Unk140E10* self, Unk12593C* arg1) {
    u32 n = FUN_00146354(&self->unk_08);
    u32 value;

    if (n != 0) {
        FUN_001486cc(n);
    }
    FUN_00156acc(arg1);
    FUN_00136c28(0x208, &value);
    FUN_00132c2c(&self->unk_08, value, 0x10000);
}
}
