/* RVCT 4.1 b1049 matched TU. */
/* The graphics library's setters on its state (docs/sdk.md): FUN_0011be70 (0x11BE70) sets the callback of either screen
 * or both, FUN_00129390 (0x129390) allocates the current screen's buffer in place of the one it had, and FUN_00129a04
 * (0x129A04) sets a value of the bound command list. Written from the game's code. */
#include "global.h"

NngxAllocFunc D_006A3DB0 = NULL;
NngxFreeFunc D_006A3DB4 = NULL;

extern "C" {

void FUN_0011be70(s32 name, void (*func)(u32 name)) {
    switch (name) {
        case 0x400:
            gNngxState.unk_15C = func;
            return;
        case 0x401:
            gNngxState.unk_160 = func;
            return;
        case 0x402:
            gNngxState.unk_15C = func;
            gNngxState.unk_160 = func;
            return;
    }
}

void FUN_00129390(u32 format, s32 width, s32 height, u32 location) {
    NngxDisplayBuffer* buffer = gNngxState.unk_128[gNngxState.unk_124];
    s32 bytes;

    switch (format) {
        case 0x8051: // GL_RGB8
            bytes = 3;
            break;
        case 0x8058: // GL_RGBA8
            bytes = 4;
            break;
        case 0x8056: // GL_RGBA4
        case 0x8057: // GL_RGB5_A1
        case 0x8D62: // GL_RGB565
            bytes = 2;
            break;
        default:
            return;
    }
    switch (location) {
        case 0x10000: // the heap in FCRAM
        case 0x20000: // video memory, bank A
        case 0x30000: // video memory, bank B
            break;
        default:
            return;
    }
    if (buffer->data != NULL && D_006A3DB4 != NULL) {
        D_006A3DB4(buffer->location, 0x104, buffer->name, buffer->data);
    }
    buffer->data = D_006A3DB0 != NULL ? D_006A3DB0(location, 0x104, buffer->name, bytes * width * height) : NULL;
    buffer->location = location;
    buffer->format = format;
    buffer->width = width;
    buffer->height = height;
}

void FUN_00129a04(s32 name, u32 value) {
    GxCmdlist* list = gNngxState.boundCmdlist;

    if (list != NULL) {
        switch (name) {
            case 0x200:
                list->state = value;
                break;
            case 0x20F:
                list->unk_3D = value != 0;
                break;
        }
    }
}
}
