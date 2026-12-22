/* armcc 5.04 b82 matched TU. */
/* FUN_00136264 (0x136264): whether the byte at +0xC is 1. Written from the game's code. */
#include "global.h"

typedef struct Unk136264 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u8 unk_C;
} Unk136264;

extern "C" {

bool FUN_00136264(Unk136264* self) {
    return self->unk_C == 1;
}
}
