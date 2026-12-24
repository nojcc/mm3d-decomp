/* armcc 5.04 b82 matched TU. */
/* FUN_00602a38 (0x602A38): opens the screen: its layout, its sound and its state. Written from the game's code. */
#include "global.h"

typedef struct Unk602A38 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void* unk_08;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ char unk_0D[0x7];
    /* 0x14 */ u8 unk_14;
} Unk602A38;

extern "C" {

void FUN_00602a38(Unk602A38* self) {
    FUN_005ffe98((struct Unk5FFE98*)self->unk_08, 0x5743);
    FUN_005ffea8(self->unk_08, 9);
    FUN_005ff830((struct Unk5FF8F0*)self->unk_08, 0, 1);
    self->unk_0C = 4;
    self->unk_14 = 0;
}
}
