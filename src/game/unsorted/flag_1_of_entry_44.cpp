/* armcc 5.04 b82 matched TU. */
/* FUN_0015aca0 (0x15ACA0): bit 1 of the first byte of an 0x18-byte entry at +0x44. 0x143EF4 hides a widget with it.
 * Written from the game's code. */
#include "global.h"

struct Unk15ACA0Entry {
    /* 0x00 */ u8 unk_00_0 : 1;
    u8 unk_00_1 : 1;
    /* 0x01 */ char unk_01[0x17];
}; // size = 0x18

struct Unk15ACA0 {
    /* 0x00 */ char unk_00[0x44];
    /* 0x44 */ Unk15ACA0Entry entries[1]; // length not known
};

extern "C" {

bool FUN_0015aca0(Unk15ACA0* self, s32 index) {
    return self->entries[index].unk_00_1;
}
}
