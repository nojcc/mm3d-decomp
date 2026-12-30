// Where the display's captured screens go in one buffer: FUN_00154674 fills it in, and FUN_0013f888 and FUN_005d0414
// send its 0x20 bytes to the applet service (APT_SendCaptureBufferInfo_Locked, 0x1547A8). Written from the game's code.
#ifndef MM3D_SDK_CAPTURE_BUFFER_H
#define MM3D_SDK_CAPTURE_BUFFER_H

#include "types.h"

// One screen's place in the buffer.
typedef struct Unk7B2890Screen {
    /* 0x0 */ u32 unk_0;  // the screen's offset
    /* 0x4 */ u32 unk_4;  // the offset of its second frame buffer; the first's when there is no second
    /* 0x8 */ s32 format; // copied from the display's capture information (include/sdk/gsp_capture.h)
} Unk7B2890Screen;        // size = 0xC

typedef struct Unk7B2890 {
    /* 0x00 */ u32 unk_00;  // the bytes the buffer takes
    /* 0x04 */ bool unk_04; // the top screen's two frame buffers differ
    /* 0x08 */ Unk7B2890Screen top;
    /* 0x14 */ Unk7B2890Screen bottom;
} Unk7B2890; // size = 0x20

#ifdef __cplusplus
extern "C" {
#endif

void FUN_00154674(Unk7B2890* info); // 0x154674

#ifdef __cplusplus
}
#endif

#endif
