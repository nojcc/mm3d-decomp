/* armcc 5.04 b82 matched TU. */
/* FUN_0060d2d8 (0x60D2D8): 1 when the word at +0 is zero, else the byte at +0x50. Written from the game's code. */
#include "global.h"

typedef struct Unk60D2D8 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ char unk_4[0x4C];
    /* 0x50 */ u8 unk_50;
} Unk60D2D8;

extern "C" {

u8 FUN_0060d2d8(Unk60D2D8* self) {
    if (self->unk_0 == NULL) {
        return true;
    }
    return self->unk_50;
}
}
