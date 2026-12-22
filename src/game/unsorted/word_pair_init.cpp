/* armcc 5.04 b82 matched TU. */
/* FUN_001b4f24 (0x1B4F24): sets the word at +0 to -1 and the one at +4 to 0. Written from the game's code. */
#include "global.h"

typedef struct Unk1B4F24 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
} Unk1B4F24;

extern "C" {

void FUN_001b4f24(Unk1B4F24* self) {
    self->unk_0 = -1;
    self->unk_4 = 0;
}
}
