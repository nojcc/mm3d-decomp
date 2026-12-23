/* armcc 5.04 b82 matched TU. */
/* FUN_002183b8 (0x2183B8): whether the C-Stick is near its center. FUN_00221870 (0x221870): whether the stick
 * at +0x40 is near its center. Written from the game's code. */
#include "global.h"

typedef struct Unk2183B8 {
    /* 0x00 */ char unk_00[0x58];
    /* 0x58 */ f32 cStickX;
    /* 0x5C */ f32 cStickY;
} Unk2183B8;

typedef struct Unk221870 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 stickX;
    /* 0x44 */ f32 stickY;
} Unk221870;

extern "C" {

bool FUN_002183b8(Unk2183B8* self) {
    return SQ(self->cStickX) + SQ(self->cStickY) < 5.198f;
}

bool FUN_00221870(Unk221870* self) {
    return SQ(self->stickX) + SQ(self->stickY) < 5.198f;
}
}
