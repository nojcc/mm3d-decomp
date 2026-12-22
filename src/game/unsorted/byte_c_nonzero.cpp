/* armcc 5.04 b82 matched TU. */
/* FUN_00136274 (0x136274): whether the byte at +0xC is nonzero. Written from the game's code. */
#include "global.h"

typedef struct Unk136274 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u8 unk_C;
} Unk136274;

extern "C" {

bool FUN_00136274(Unk136274* self) {
    return self->unk_C != 0;
}
}
