/* armcc 5.04 b82 matched TU. */
/* FUN_0059b390 (0x59B390): resets the two fades, and plays the widget's animation. Written from the game's code. */
#include "global.h"

typedef struct Unk59B390 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ struct Unk5F325C* unk_40;
} Unk59B390;

extern "C" {

void FUN_0059b390(Unk59B390* self) {
    FUN_001e4388(1, 0.0f);
    FUN_001e4388(0, 1.0f);
    FUN_001e4518(1, 0.0f);
    FUN_001e4518(0, 1.0f);
    FUN_005f325c(self->unk_40);
}
}
