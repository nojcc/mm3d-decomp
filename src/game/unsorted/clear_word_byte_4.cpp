/* armcc 5.04 b82 matched TU. */
/* FUN_005d8270 (0x5D8270): clears the word at +0 and the byte at +4. Written from the game's code. */
#include "global.h"

typedef struct Unk5D8270 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u8 unk_4;
} Unk5D8270;

extern "C" {

void FUN_005d8270(Unk5D8270* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
}
}
