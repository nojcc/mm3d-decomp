/* FUN_0015acb8 (0x15ACB8): bit 2 of the byte at +4 of entry index (0x18 bytes each, from +0x40) of an object whose
 * class has no header (0x13429C and 0x143EF4 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk15ACB8Entry {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 unk_04_0 : 2;
    /* 0x04 */ u8 unk_04_2 : 1;
    /* 0x05 */ char unk_05[0x13];
} Unk15ACB8Entry; // size = 0x18

typedef struct Unk15ACB8 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ Unk15ACB8Entry entries[1]; // the count is not known
} Unk15ACB8;

extern "C" u32 FUN_0015acb8(Unk15ACB8* self, s32 index) {
    return self->entries[index].unk_04_2;
}
