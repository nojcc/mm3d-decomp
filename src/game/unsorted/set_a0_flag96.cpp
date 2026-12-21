/* FUN_00193dd4 (0x193DD4): stores a value at +0xA0 and whether it is positive in the byte at +0x96 of an object
 * whose class has no header (0x193CE4 and 0x1C030C call it). Written from the game's code: no zeldaret counterpart.
 */
#include "global.h"

typedef struct Unk193DD4 {
    /* 0x00 */ char unk_00[0x96];
    /* 0x96 */ u8 unk_96;
    /* 0x97 */ char unk_97[0x9];
    /* 0xA0 */ s32 unk_A0;
} Unk193DD4;

extern "C" void FUN_00193dd4(Unk193DD4* self, s32 value) {
    self->unk_A0 = value;
    self->unk_96 = value > 0;
}
