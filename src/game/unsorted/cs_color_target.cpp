/* FUN_0059dc18 (0x59DC18): copies a four-float color, passed in s0 to s3, to +0x170 of the object at
 * play->csCtx.unk_09C (callers 0x44A34C and 0x493AB8); FUN_0059dc2c (0x59DC2C) copies one to its +0x160, for the
 * same callers, FUN_0059dc78 (0x59DC78) to its +0x180 and FUN_0059dcb8 (0x59DCB8) to its +0x190. Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"

struct CsColorTarget {
    /* 0x000 */ char unk_000[0x160];
    /* 0x160 */ Color_RGBAf color2;
    /* 0x170 */ Color_RGBAf color;
    /* 0x180 */ Color_RGBAf color3;
    /* 0x190 */ Color_RGBAf color4;
};

extern "C" void FUN_0059dc18(PlayState* play, Color_RGBAf color) {
    play->csCtx.unk_09C->color = color;
}

extern "C" void FUN_0059dc2c(PlayState* play, Color_RGBAf color) {
    play->csCtx.unk_09C->color2 = color;
}

extern "C" void FUN_0059dc78(PlayState* play, Color_RGBAf color) {
    play->csCtx.unk_09C->color3 = color;
}

extern "C" void FUN_0059dcb8(PlayState* play, Color_RGBAf color) {
    play->csCtx.unk_09C->color4 = color;
}
