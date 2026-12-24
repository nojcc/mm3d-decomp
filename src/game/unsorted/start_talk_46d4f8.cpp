/* armcc 5.04 b82 matched TU. */
/* FUN_003bda1c (0x3BDA1C): starts the talk when the player is close, and waits for it. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk3BDA1C {
    /* 0x000 */ char unk_000[0x1F8];
    /* 0x1F8 */ void* actionFunc;
} Unk3BDA1C;

typedef struct Unk3BDA1CP {
    /* 0x0000 */ char unk_0000[0x8705];
    /* 0x8705 */ u8 unk_8705;
    /* 0x8706 */ char unk_8706[0x137];
    /* 0x883D */ u8 unk_883D;
} Unk3BDA1CP;

extern "C" {

void FUN_003bda1c(Unk3BDA1C* self, Unk3BDA1CP* play) {
    if (FUN_00444b50(self, play, 0, 1, play->unk_8705, 2, 60, 3)) {
        play->unk_883D = 64;
        self->actionFunc = (void*)FUN_0046d4f8;
    }
}
}
