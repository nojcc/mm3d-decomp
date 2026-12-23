/* armcc 5.04 b82 matched TU. */
/* FUN_001272c4 (0x1272C4): returns a size's ratio, height over width, with the two of them. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1272C4Ratio {
    /* 0x0 */ f32 ratio;
    /* 0x4 */ f32 height;
    /* 0x8 */ f32 width;
} Unk1272C4Ratio;

typedef struct Unk1272C4 {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ f32 width;
    /* 0x50 */ char unk_50[0xC];
    /* 0x5C */ f32 height;
} Unk1272C4;

extern "C" {

Unk1272C4Ratio FUN_001272c4(Unk1272C4* self) {
    Unk1272C4Ratio out;

    out.height = self->height;
    out.width = self->width;
    out.ratio = out.height / out.width;
    return out;
}
}
