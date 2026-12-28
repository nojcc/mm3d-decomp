// ScreenCapture.cpp's object, which the location records of its allocations name.
#ifndef MM3D_GREZZO_SCREEN_CAPTURE_H
#define MM3D_GREZZO_SCREEN_CAPTURE_H

#include "types.h"

struct ScreenCapture {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8* images[2]; // one for each eye
    /* 0x0C */ char unk_0C[0x10];
    /* 0x1C */ u8 request; // 2 picks the smaller images
    /* 0x1D */ u8 step;
    /* 0x1E */ u8 done;
};

extern "C" {
void FUN_001205e0(ScreenCapture* self, s32 index, s32 eye, s32 small); // 0x1205E0
void FUN_0011232c(ScreenCapture* self, s32 index);                     // 0x11232C
}

#endif
