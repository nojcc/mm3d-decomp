/* armcc 5.04 b82 matched TU. */
/* FUN_005da6a8 (0x5DA6A8): sets a float, a word and a byte and clears the word between them. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5DA6A8 {
    /* 0x000 */ char unk_000[0x137];
    /* 0x137 */ u8 unk_137;
    /* 0x138 */ char unk_138[0x2C];
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
} Unk5DA6A8;

extern "C" {

void FUN_005da6a8(Unk5DA6A8* self, f32 value, s32 arg2, u8 arg3) {
    self->unk_164 = value;
    self->unk_16C = arg2;
    self->unk_168 = 0;
    self->unk_137 = arg3;
}
}
