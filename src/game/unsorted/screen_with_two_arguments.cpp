/* armcc 5.04 b82 matched TU. */
/* FUN_0060a1cc (0x60A1CC): closes the last screen and keeps two arguments with the size 400 by 240. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk60A1CC {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
} Unk60A1CC;

extern "C" {

void FUN_0060a1cc(Unk60A1CC* self, void* arg1, void* arg2) {
    FUN_00198708(self);
    self->unk_0C = arg1;
    self->unk_10 = arg2;
    self->unk_14 = 400;
    self->unk_16 = 240;
    SREG(89) = 6;
}
}
