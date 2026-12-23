/* armcc 5.04 b82 matched TU. */
/* FUN_005d0cfc (0x5D0CFC): clears the record to its first values. Written from the game's code. */
#include "global.h"

typedef struct Unk5D0CFC {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[62];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48[14];
} Unk5D0CFC;

extern "C" {

void FUN_005d0cfc(Unk5D0CFC* self) {
    s32 i;

    self->unk_00 = 1;
    self->unk_01 = 0;
    for (i = 0; i < 62; i++) {
        self->unk_02[i] = 0;
    }
    self->unk_40 = -1;
    self->unk_44 = 0;
    for (i = 0; i < 14; i++) {
        self->unk_48[i] = 0;
    }
}
}
