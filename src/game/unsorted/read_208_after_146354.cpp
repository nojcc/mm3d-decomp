/* armcc 5.04 b82 matched TU. */
/* FUN_005e6600 (0x5E6600): calls FUN_001486cc when FUN_00146354 says so for +8, then reads a word with FUN_00136c28 for
 * 0x208 and hands it to FUN_00132c2c for +8 with 0x10000. Written from the game's code. */
#include "unk_132c2c.h"

typedef struct Unk5E6600 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ Unk132C2C unk_8;
} Unk5E6600;

extern "C" {

u32 FUN_00146354(Unk132C2C* p);      // 0x146354
void FUN_00136c28(u32 id, u32* out); // 0x136C28

void FUN_005e6600(void* model) {
    Unk5E6600* self = (Unk5E6600*)model;
    u32 value;
    u32 amount = FUN_00146354(&self->unk_8);

    if (amount != 0) {
        FUN_001486cc(amount);
    }
    FUN_00136c28(0x208, &value);
    FUN_00132c2c(&self->unk_8, value, 0x10000);
}
}
