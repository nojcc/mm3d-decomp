/* armcc 5.04 b82 matched TU. */
/* FUN_00154378 (0x154378): copies the display's capture information, one field at a time. Written from the game's
 * code. */
#include "global.h"
#include "sdk/gsp_capture.h"

extern "C" {

void FUN_00154378(GspCaptureInfo* out) {
    if (out != NULL) {
        GspCaptureInfo info;

        FUN_00164e24(&info);
        out->top.framebuf0 = info.top.framebuf0;
        out->top.framebuf1 = info.top.framebuf1;
        out->bottom.framebuf0 = info.bottom.framebuf0;
        out->bottom.framebuf1 = info.bottom.framebuf1;
        out->top.format = info.top.format;
        out->bottom.format = info.bottom.format;
        out->top.stride = info.top.stride;
        out->bottom.stride = info.bottom.stride;
    }
}
}
