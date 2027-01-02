/* RVCT 4.1 b1049 matched TU. */
/* FUN_00129004 (0x129004): reads a value of the bound renderbuffer by its OpenGL number; the component sizes are 0
 * where its format has none. Written from the game's code. */
#include "global.h"
#include "unk_6a3a94.h"

extern "C" {

void FUN_00129004(u32 target, u32 pname, s32* params) {
    Unk149370* image = &D_006A3A94->boundRenderbuffer->image;

    switch (pname) {
        case 0x8D42: // GL_RENDERBUFFER_WIDTH
            *params = image->width;
            break;
        case 0x8D43: // GL_RENDERBUFFER_HEIGHT
            *params = image->height;
            break;
        case 0x8D44: // GL_RENDERBUFFER_INTERNAL_FORMAT
            *params = image->format;
            break;
        case 0x6792: // the data's address
            *params = (s32)image->data;
            break;
        case 0x8D50:                          // GL_RENDERBUFFER_RED_SIZE
        case 0x8D51:                          // GL_RENDERBUFFER_GREEN_SIZE
        case 0x8D52:                          // GL_RENDERBUFFER_BLUE_SIZE
        case 0x8D53:                          // GL_RENDERBUFFER_ALPHA_SIZE
            if (image->format == 0x8058       // GL_RGBA8
                || image->format == 0x8057    // GL_RGB5_A1
                || image->format == 0x8D62    // GL_RGB565
                || image->format == 0x8056    // GL_RGBA4
                || image->format == 0x1908    // GL_RGBA
                || image->format == 0x1907) { // GL_RGB
                *params = image->unk_24[pname - 0x8D50];
            } else {
                *params = 0;
            }
            break;
        case 0x8D54:                          // GL_RENDERBUFFER_DEPTH_SIZE
        case 0x8D55:                          // GL_RENDERBUFFER_STENCIL_SIZE
            if (image->format == 0x81A5       // GL_DEPTH_COMPONENT16
                || image->format == 0x81A6    // GL_DEPTH_COMPONENT24
                || image->format == 0x88F0) { // GL_DEPTH24_STENCIL8
                *params = image->unk_24[pname - 0x8D54];
            } else {
                *params = 0;
            }
            break;
    }
}
}
