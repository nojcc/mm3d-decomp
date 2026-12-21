/* FUN_005d4448 (0x5D4448): stores (n + 1) squared, divided by 4, as the u16 at +0x14 of an object whose class has
 * no header (FUN_005d7bc0 and two others call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk5D4448 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u16 unk_14;
} Unk5D4448;

extern "C" void FUN_005d4448(Unk5D4448* self, s32 n) {
    n++;
    self->unk_14 = (n * n) / 4;
}
