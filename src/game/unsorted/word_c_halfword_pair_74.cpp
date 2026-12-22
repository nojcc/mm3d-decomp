/* armcc 5.04 b82 matched TU. */
/* FUN_0011f870 (0x11F870): stores its first argument at +0xC and copies two halfwords from its second to +0x74. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk11F870Pair {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
} Unk11F870Pair;

typedef struct Unk11F870 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x64];
    /* 0x74 */ Unk11F870Pair unk_74;
} Unk11F870;

extern "C" {

void FUN_0011f870(Unk11F870* self, u32 arg1, Unk11F870Pair* pair) {
    self->unk_0C = arg1;
    self->unk_74.unk_0 = pair->unk_0;
    self->unk_74.unk_2 = pair->unk_2;
}
}
