/* armcc 5.04 b82 matched TU. */
/* FUN_005b4b80 (0x5B4B80): decrements the halfword at +0x40. Written from the game's code. */
#include "global.h"

typedef struct Unk5B4B80 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ u16 unk_40;
} Unk5B4B80;

extern "C" {

void FUN_005b4b80(Unk5B4B80* self) {
    self->unk_40--;
}
}
