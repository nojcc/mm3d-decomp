// Colours.
#ifndef MM3D_COLOR_H
#define MM3D_COLOR_H

#include "types.h"

// From zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997, include/color.hpp.
typedef struct Color_RGBA8 {
    uint8_t r, g, b, a;
} Color_RGBA8; // size = 0x4

typedef struct Color_RGB8 {
    uint8_t r, g, b;
} Color_RGB8; // size = 0x3

// MM3D's: four floats, the colour FUN_005e6aec copies (EnTest7_WarpCsPart5's black).
typedef struct Color_RGBAf {
    f32 r, g, b, a;
} Color_RGBAf; // size = 0x10

#endif
