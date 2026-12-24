/* RVCT 4.1 b1049 matched TU. */
/* FUN_00164e24 (0x164E24): the display's capture information, checked. Written from the game's code. */
#include "global.h"
#include "sdk/gsp_capture.h"

extern "C" {

void FUN_00164e24(GspCaptureInfo* out) {
    GSPGPU_ImportDisplayCaptureInfo(FUN_00154264(), out);
    if ((out->top.format & 0x70) == 0) {
        out->top.format = -1;
    } else {
        if ((out->top.format & 0x20) == 0) {
            out->top.framebuf1 = out->top.framebuf0;
        }
        out->top.format &= 7;
    }
    out->bottom.format &= 7;
    if (out->top.framebuf0 == NULL) {
        out->top.format = -1;
    }
    if (out->top.framebuf1 == NULL) {
        out->top.format = -1;
    }
    if (out->bottom.framebuf0 == NULL) {
        out->bottom.format = -1;
    }
    out->bottom.framebuf1 = out->bottom.framebuf0;
}
}
