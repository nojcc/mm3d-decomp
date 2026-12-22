/* armcc 5.04 b82 matched TU. */
/* FUN_00151698 (0x151698): sets a material's colors to their defaults and clears its words. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk151698 {
    /* 0x00 */ u8 colors[4][4];
    /* 0x10 */ s32 unk_10[2];
    /* 0x18 */ u8 unk_18;
    /* 0x1C */ s32 unk_1C[4];
} Unk151698;

extern "C" {

Unk151698* FUN_00151698(Unk151698* self) {
    self->colors[0][0] = 0;
    self->colors[0][1] = 0;
    self->colors[0][2] = 0;
    self->colors[0][3] = 0;
    self->colors[1][0] = 255;
    self->colors[1][1] = 255;
    self->colors[1][2] = 255;
    self->colors[1][3] = 0;
    self->colors[2][0] = 0;
    self->colors[2][1] = 0;
    self->colors[2][2] = 255;
    self->colors[2][3] = 255;
    self->colors[3][0] = 255;
    self->colors[3][1] = 255;
    self->colors[3][2] = 255;
    self->colors[3][3] = 255;
    self->unk_10[0] = 0;
    self->unk_10[1] = 0;
    self->unk_18 = 0;
    self->unk_1C[0] = 0;
    self->unk_1C[1] = 0;
    self->unk_1C[2] = 0;
    self->unk_1C[3] = 0;
    return self;
}
}
