/* armcc 5.04 b82 matched TU. */
/* FUN_005ebf00 (0x5EBF00): sets its state bytes to their defaults. Written from the game's code. */
#include "global.h"

typedef struct Unk5EBF00 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5;
    /* 0x6 */ u8 unk_6;
    /* 0x7 */ u8 unk_7;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9[6];
    /* 0xF */ u8 unk_F;
} Unk5EBF00;

extern "C" {

Unk5EBF00* FUN_005ebf00(Unk5EBF00* self) {
    self->unk_4 = 0;
    self->unk_6 = 6;
    self->unk_7 = 7;
    self->unk_8 = 1;
    self->unk_9[0] = 0;
    self->unk_9[1] = 0;
    self->unk_9[2] = 0;
    self->unk_9[3] = 0;
    self->unk_9[4] = 0;
    self->unk_9[5] = 0;
    self->unk_F = 255;
    return self;
}
}
