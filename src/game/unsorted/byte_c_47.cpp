/* armcc 5.04 b82 matched TU. */
/* FUN_001551dc (0x1551DC): clears the word at +4, sets the byte at +0xC to 47 and clears the byte at +0xD. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk1551DC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ char unk_8[0x4];
    /* 0xC */ u8 unk_C;
    /* 0xD */ u8 unk_D;
} Unk1551DC;

extern "C" {

void FUN_001551dc(Unk1551DC* self) {
    self->unk_4 = 0;
    self->unk_C = 47;
    self->unk_D = 0;
}
}
