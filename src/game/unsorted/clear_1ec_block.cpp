/* armcc 5.04 b82 matched TU. */
/* FUN_00169aec (0x169AEC): a constructor: clears the block. Written from the game's code. */
#include "global.h"

typedef struct Unk169AEC {
    /* 0x000 */ s16 unk_000;
    /* 0x002 */ s16 unk_002;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ u32 unk_008[0x78];
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ u8 unk_1EE;
} Unk169AEC;

extern "C" {

Unk169AEC* FUN_00169aec(Unk169AEC* self) {
    self->unk_000 = 0;
    self->unk_002 = 0;
    self->unk_004 = 0.0f;
    self->unk_1E8 = 0.0f;
    self->unk_1EC = 0;
    self->unk_1EE = 0;
    memset(self->unk_008, 0, sizeof(self->unk_008));
    return self;
}
}
