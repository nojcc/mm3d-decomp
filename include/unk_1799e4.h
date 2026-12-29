// Rectangles on a lane of the 0x71B000 object (grezzo/class_0063a44c.h).
#ifndef MM3D_UNK_1799E4_H
#define MM3D_UNK_1799E4_H

#include "types.h"
#include "color.h"

typedef struct {
    /* 0x0 */ f32 top;
    /* 0x4 */ f32 bottom;
    /* 0x8 */ f32 left;
    /* 0xC */ f32 right;
} ShrinkWindowRect; // size = 0x10

#ifdef __cplusplus
extern "C" {
#endif
void FUN_001798f4(struct Unk63A44C* obj, s32 lane, const Color_RGBAf* color, const ShrinkWindowRect* rect,
                  s32 order); // 0x1798F4: FUN_001799e4 at a depth of 0
void FUN_001799e4(struct Unk63A44C* obj, s32 lane, const Color_RGBAf* color, const ShrinkWindowRect* rect, s32 order,
                  f32 z); // 0x1799E4
#ifdef __cplusplus
}
#endif

#endif
