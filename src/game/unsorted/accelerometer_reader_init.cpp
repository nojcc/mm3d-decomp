/* armcc 5.04 b82 matched TU. */
/* FUN_001149f0 (0x1149F0): sets up an accelerometer reader: clears it, turns the accelerometer on and reads one sample.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1149F0Sample {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} Unk1149F0Sample; // size = 0x6

typedef struct Unk1149F0 {
    /* 0x00 */ void* hid;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ char unk_14[0x34];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s64 unk_50;
} Unk1149F0;

extern "C" {

Unk1149F0* FUN_001149f0(Unk1149F0* self, void* hid) {
    Unk1149F0Sample sample;
    s32 count;

    self->hid = hid;
    self->unk_04 = 0;
    self->unk_06 = 0x80;
    self->unk_48 = 0;
    self->unk_49 = 0;
    self->unk_50 = self->unk_4C = -1;
    HIDUSER_EnableAccelerometer();
    self->unk_08 = 0;
    self->unk_0A = 0;
    self->unk_0C = 0;
    self->unk_0E = 0;
    self->unk_10 = 0;
    self->unk_12 = 0;
    FUN_001227b4(self);
    self->unk_48 = 0;
    self->unk_49 = 0;
    FUN_0012285c(self, &sample, &count, 1);
    return self;
}
}
