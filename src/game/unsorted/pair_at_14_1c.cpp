/* FUN_001b4654 (0x1B4654): writes word index of the two arrays at +0x14 and +0x1C of an object whose class has no
 * header through two out pointers (0x16296C and 0x1C1664 call it). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

struct Unk1B4654 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 unk_14[2];
    /* 0x1C */ s32 unk_1C[2];
};

extern "C" void FUN_001b4654(Unk1B4654* self, s32 index, s32* a, s32* b) {
    *a = self->unk_14[index];
    *b = self->unk_1C[index];
}
