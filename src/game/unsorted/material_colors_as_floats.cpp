/* armcc 5.04 b82 matched TU. */
/* FUN_0016ad24 (0x16AD24): the material's first color as floats. FUN_0016ab88 (0x16AB88): the material's second
 * color as floats. FUN_0016abf4 (0x16ABF4): the material's third color as floats. Written from the game's code.
 * FUN_0016ad90 (0x16AD90): one of the two colors after those; opaque black past them. The
 * game stores that black's b, g and r in this order (0x16AE34 to 0x16AE3C), as one chained assignment does. */
#include "global.h"

typedef struct Unk16AB88M {
    /* 0x00 */ char unk_00[0xA0];
    /* 0xA0 */ Color_RGBA8 color0;
    /* 0xA4 */ Color_RGBA8 color1;
    /* 0xA8 */ Color_RGBA8 color2;
    /* 0xAC */ Color_RGBA8 colors3[2];
} Unk16AB88M;

extern "C" {

void FUN_0016ad24(Unk16AB88M** self, Color_RGBAf* out) {
    out->r = (*self)->color0.r / 255.0f;
    out->g = (*self)->color0.g / 255.0f;
    out->b = (*self)->color0.b / 255.0f;
    out->a = (*self)->color0.a / 255.0f;
}

void FUN_0016ab88(Unk16AB88M** self, Color_RGBAf* out) {
    out->r = (*self)->color1.r / 255.0f;
    out->g = (*self)->color1.g / 255.0f;
    out->b = (*self)->color1.b / 255.0f;
    out->a = (*self)->color1.a / 255.0f;
}

void FUN_0016abf4(Unk16AB88M** self, Color_RGBAf* out) {
    out->r = (*self)->color2.r / 255.0f;
    out->g = (*self)->color2.g / 255.0f;
    out->b = (*self)->color2.b / 255.0f;
    out->a = (*self)->color2.a / 255.0f;
}

void FUN_0016ad90(Unk16AB88M** self, u32 index, Color_RGBAf* out) {
    if (index < 2) {
        out->r = (*self)->colors3[index].r / 255.0f;
        out->g = (*self)->colors3[index].g / 255.0f;
        out->b = (*self)->colors3[index].b / 255.0f;
        out->a = (*self)->colors3[index].a / 255.0f;
    } else {
        out->r = out->g = out->b = 0.0f;
        out->a = 1.0f;
    }
}
}
