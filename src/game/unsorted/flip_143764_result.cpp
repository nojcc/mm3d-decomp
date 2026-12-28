/* armcc 5.04 b82 matched TU. */
/* FUN_00135f04 (0x135F04): returns 0 when the word at +0x10 is 0, and otherwise what FUN_00143764 returns for it with
 * bit 0 flipped. Written from the game's code. */
#include "global.h"

typedef struct Unk135F04 {
    /* 0x0 */ char unk_0[0x10];
    /* 0x10 */ struct Unk143764* unk_10;
} Unk135F04;

extern "C" {

s32 FUN_00143764(struct Unk143764* self); // 0x143764

s32 FUN_00135f04(Unk135F04* self) {
    if (self->unk_10 == NULL) {
        return 0;
    }
    return FUN_00143764(self->unk_10) ^ 1;
}
}
