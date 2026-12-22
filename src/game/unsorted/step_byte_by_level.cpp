/* armcc 5.04 b82 matched TU. */
/* FUN_0050d024 (0x50D024): moves the byte at +2 up by 7 to at most 135 when the signed byte at +1 is above 30, else
 * down by 9 to at least 0. FUN_003423e0 (0x3423E0): moves the byte at +0x216 up by 7 to at most 255 at night, else
 * down by 7 to at least 0. Written from the game's code. */
#include "global.h"

typedef struct Unk50D024 {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ s8 unk_1;
    /* 0x2 */ u8 unk_2;
} Unk50D024;

typedef struct Unk3423E0 {
    /* 0x0 */ char unk_0[0x216];
    /* 0x216 */ u8 alpha;
} Unk3423E0;

extern "C" {

void FUN_0050d024(Unk50D024* self) {
    if (self->unk_1 > 30) {
        if (self->unk_2 < 128) {
            self->unk_2 += 7;
        } else {
            self->unk_2 = 135;
        }
    } else {
        if (self->unk_2 > 9) {
            self->unk_2 -= 9;
        } else {
            self->unk_2 = 0;
        }
    }
}

void FUN_003423e0(Unk3423E0* self) {
    if (gCommonData.save.isNight) {
        if (self->alpha < 248) {
            self->alpha += 7;
        } else {
            self->alpha = 255;
        }
    } else {
        if (self->alpha > 7) {
            self->alpha -= 7;
        } else {
            self->alpha = 0;
        }
    }
}
}
