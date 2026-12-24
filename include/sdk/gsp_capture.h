// The capture information of gsp::Gpu's command 0x18 (docs/sdk.md); the fields are named after libctru's.
#ifndef MM3D_SDK_GSP_CAPTURE_H
#define MM3D_SDK_GSP_CAPTURE_H

#include "types.h"

// One screen's frame buffers.
typedef struct GspCaptureInfoEntry {
    /* 0x0 */ void* framebuf0; // the left eye's on the top screen
    /* 0x4 */ void* framebuf1; // the right eye's
    /* 0x8 */ s32 format;      // -1 when a frame buffer is missing
    /* 0xC */ u32 stride;
} GspCaptureInfoEntry; // size = 0x10

typedef struct GspCaptureInfo {
    /* 0x00 */ GspCaptureInfoEntry top;
    /* 0x10 */ GspCaptureInfoEntry bottom;
} GspCaptureInfo; // size = 0x20

#ifdef __cplusplus
extern "C" {
#endif

void GSPGPU_ImportDisplayCaptureInfo(char* session, GspCaptureInfo* out); // 0x17BB6C
void FUN_00164e24(GspCaptureInfo* out);                                   // 0x164E24: the capture information, checked

#ifdef __cplusplus
}
#endif

#endif
